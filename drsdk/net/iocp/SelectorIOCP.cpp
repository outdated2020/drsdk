#ifdef _WIN32
#include "SelectorIOCP.h"

SelectorIOCP::SelectorIOCP()
	: m_connectCount(0)
	, m_errorCount(0)
	, m_nCpuThreadNums(0)
	, m_maxConnectionCount(DEFAULT_MAX_CONNECTION_CNT)
	, m_bStart(false)
	, m_bIsInit(false)
	, m_hIOCP(NULL)
	, m_hShutdownEvent(NULL)
	, m_lpfnGetAcceptExSockAddrs(NULL)
	, m_lpfnAcceptEx(NULL)
{

}

SelectorIOCP::~SelectorIOCP()
{
	Uninit();
}

SelectorRes SelectorIOCP::Init()
{
	if(m_bIsInit)
	{
		return SELECTOR_SUCCESS;
	}
	if(!LoadSockLib())
	{
		return SELECTOR_INIT_SOCK_LIB_ERR;
	}
	m_hIOCP = CreateIoCompletionPort(INVALID_HANDLE_VALUE, NULL, 0, 0 );
	if(NULL == m_hIOCP)
	{
		LOG_ERROR("Create IOCP failed:%d", WSAGetLastError());
		return SELECTOR_CREATE_IOCP_ERR;
	}
	m_bIsInit = true;
	return SELECTOR_SUCCESS;
}

SelectorRes SelectorIOCP::Uninit()
{
	if(!m_bIsInit)
	{
		return SELECTOR_UNINITIALIZED_ERR;
	}
	if(m_bStart)
	{
		Stop();
	}
	if(m_hIOCP)
	{
		CloseHandle(m_hIOCP);
		m_hIOCP = NULL;
	}
	UnloadSocketLib();
	m_bIsInit = false;
	return SELECTOR_SUCCESS;
}

SelectorRes SelectorIOCP::Start()
{
	if(!m_bIsInit)
	{
		LOG_ERROR("Please init at first");
		return SELECTOR_UNINITIALIZED_ERR;
	}
	if(m_bStart)
	{
		return SELECTOR_SUCCESS;
	}
	//create exit event
	m_hShutdownEvent = CreateEvent(NULL, TRUE, FALSE, NULL);

	SYSTEM_INFO si;
	GetSystemInfo(&si);

	int m_nProcessors = si.dwNumberOfProcessors;
	m_nCpuThreadNums = 2 * m_nProcessors;
	m_phWorkerThreads = new HANDLE[m_nCpuThreadNums];

	LOG_INFO("Start iocp thread's num:%d", m_nCpuThreadNums);
	for (auto i = 0; i < m_nCpuThreadNums; i++)
	{
		WorkerThreadParam* pThreadParams = new WorkerThreadParam;
		pThreadParams->pIOCP = this;
		pThreadParams->nThreadNum = i;
		m_phWorkerThreads[i] = ::CreateThread(0, 0, Run, (void*)pThreadParams, 0, (LPDWORD)&pThreadParams->nThreadId);
	}
	m_bStart = true;
	return SELECTOR_SUCCESS;
}

SelectorRes SelectorIOCP::Stop()
{
	if(!m_bStart)
	{
		return SELECTOR_NOT_START_ERR;
	}
	// notify closing
	SetEvent(m_hShutdownEvent);
	for (auto i = 0; i < m_nCpuThreadNums; i++)
	{
		// notify all iocp exit
		PostQueuedCompletionStatus(m_hIOCP,
			0, (DWORD)EXIT_SIGNAL, nullptr);
	}
	WaitForMultipleObjects(m_nCpuThreadNums, m_phWorkerThreads, TRUE, INFINITE);
	CloseHandle(m_hShutdownEvent);
	m_hShutdownEvent = nullptr;

	for(auto i = 0; i < m_nCpuThreadNums; i++)
	{
		CloseHandle(m_phWorkerThreads[i]);
		m_phWorkerThreads[i] = nullptr;
	}
	ClearSockCtx();
	delete [] m_phWorkerThreads;
	m_phWorkerThreads = nullptr;
	m_bStart = false;

	// for_each(m_acceptIoCtxList.begin(), m_acceptIoCtxList.end(),
	// 	[](AcceptIoContext* pAcceptIoCtx)
	// {
	// 	int ret = CancelIoEx((HANDLE)pAcceptIoCtx->acceptSock,
	// 		&pAcceptIoCtx->overlapped);
	// 	if (0 == ret)
	// 	{
	// 		int err = WSAGetLastError();
	// 		switch (err)
	// 		{
	// 		case ERROR_NOT_FOUND:
	// 			//has exited
	// 			break;
	// 		default:
	// 			LOG(LERROR, "CancelIoEx failed with error: " << WSAGetLastError());
	// 			break;
	// 		}
	// 	}
	// 	closesocket(pAcceptIoCtx->acceptSock);
	// 	pAcceptIoCtx->acceptSock = INVALID_SOCKET;

	// 	while (!HasOverlappedIoCompleted(&pAcceptIoCtx->overlapped) && ret != 0)
	// 		Sleep(1);

	// 	delete pAcceptIoCtx;
	// });
	//m_acceptIoCtxList.clear();
	return SELECTOR_SUCCESS;
}

short SelectorIOCP::Listen(SockBase* s, const std::string& ip, short port, int32_t maxConnectionCnt, bool tryNext, uint8_t tryStep)
{
	int errCode = -1;
	if(nullptr == s)
	{
		return errCode;
	}
	SOCKET ListenSocket = INVALID_SOCKET;
	SockContext* pListenCtx = new SockContext();
	do
	{
		ListenSocket = SetSocketProtocol(s->m_sockType);

		if(INVALID_SOCKET == ListenSocket)
		{
			LOG_ERROR("WSASocket err: %d", WSAGetLastError());
			errCode = -2;
			break;
		}

		if(nullptr == CreateIoCompletionPort((HANDLE)ListenSocket, m_hIOCP, (ULONG_PTR)s, 0))
		{
			LOG_ERROR("bind iocp err: %d", WSAGetLastError());
			errCode = -3;
			break;
		}

		sockaddr_in localAddress;
		memset(&localAddress, 0, sizeof(localAddress));
		localAddress.sin_family = AF_INET;
		localAddress.sin_addr.s_addr = inet_addr(ip.c_str());;
		for(auto i = 0; i < MAX_TRY_LISTEN_NUM; i+=tryStep)
		{
			m_listenPort = port+i;
			localAddress.sin_port = htons(m_listenPort);
			if (SOCKET_ERROR == bind(ListenSocket, (struct sockaddr *) &localAddress, sizeof(localAddress)))
			{
				if (tryNext)
					continue;
				else
				{
					errCode = -4;
					break;
				}
			}
			errCode = 0;
			break;
		}
		if (0 != errCode)
		{
			break;
		}
		memcpy(&pListenCtx->localAddr, &localAddress, sizeof(SOCKADDR_IN));

		if (s->m_sockType == SOCK_TYPE_UDP)
		{
			//udp bind
			pListenCtx->sockIoType = SockIoTypeBind;
			s->SetConnectStatus(ConnectStatus::CSEstablished);
			LOG_INFO("bind udp ip:%s, port:%d", ip.c_str(), m_listenPort);
			ePostRes res = DoPostRecv(pListenCtx, ListenSocket);
			if (ePostRes::PostResFailed == res
				|| ePostRes::PostResInvalidSocket == res)
			{
				errCode = -5;
				break;
			}
		}
		else
		{
			//listen
			pListenCtx->sockIoType = SockIoTypeListen;
			if(SOCKET_ERROR == listen(ListenSocket, SOMAXCONN))
			{
				LOG_ERROR("listen err:%d", WSAGetLastError());
				errCode = -5;
				break;
			}
			LOG_INFO("listen ip:%s, port:%d" , ip.c_str(), m_listenPort);
			s->SetConnectStatus(ConnectStatus::CSEstablished);

			m_lpfnAcceptEx = GetAcceptExPtr(ListenSocket);
			if (!m_lpfnAcceptEx)
			{
				errCode = -6;
				break;
			}

			m_lpfnGetAcceptExSockAddrs = GetAcceptExSockaddrsPtr(ListenSocket);
			if (!m_lpfnGetAcceptExSockAddrs)
			{
				errCode = -7;
				break;
			}

			for(auto i = 0; i < MAX_POST_ACCEPT; i++)
			{
				AcceptIoContext* pAcceptIoCtx = new AcceptIoContext;
				pAcceptIoCtx->keepalive = m_keepaliveParam.keepalive;
				pAcceptIoCtx->time = m_keepaliveParam.time;
				pAcceptIoCtx->interval = m_keepaliveParam.interval;
				pListenCtx->acceptIoCtxList.push_back(pAcceptIoCtx);
				if (!DoPostAccept(ListenSocket, s->m_sockType, pAcceptIoCtx))
				{
					errCode = -8;
					break;
				}
				s->m_acceptCount++;
			}
		}

		errCode = 0;
	} while (0);

	if(0 != errCode)
	{
		if(pListenCtx)
		{
			delete pListenCtx;
			pListenCtx = nullptr;
		}
		if(ListenSocket != INVALID_SOCKET)
		{
			closesocket(ListenSocket);
		}
		return errCode;
	}

	ReleaseSockContext(static_cast<SockContext*>(s->GetSockCtx()));
	s->SetSockCtx(pListenCtx);
	s->m_sock = ListenSocket;
	return m_listenPort;
}

int32_t SelectorIOCP::Connect(SockBase* s, const std::string& ip, short port, bool async)
{
	int errCode = -1;
	SOCKET connectSocket = INVALID_SOCKET;
	SockContext *pConnectCtx = nullptr;
	do
	{
		connectSocket = SetSocketProtocol(s->m_sockType);
		if (INVALID_SOCKET == connectSocket)
		{
			LOG_ERROR("Connect WSASocket err:%d", WSAGetLastError());
			errCode = -1;
			break;
		}

		if (NULL == CreateIoCompletionPort((HANDLE)connectSocket, m_hIOCP, (ULONG_PTR)s, 0))
		{
			LOG_ERROR("bind iocp err:%d", WSAGetLastError());
			errCode = -2;
			break;
		}

		sockaddr_in localAddr;
		memset(&localAddr, 0, sizeof(sockaddr_in));
		localAddr.sin_family = AF_INET;
		localAddr.sin_addr.s_addr = htonl(ADDR_ANY);
		localAddr.sin_port = htons(0);
		if (SOCKET_ERROR == bind(connectSocket, (struct sockaddr *)&localAddr, sizeof(localAddr)))
		{
			errCode = -3;
			break;
		}
		s->SetConnectStatus(ConnectStatus::CSEstablished);

		pConnectCtx = AllocSockContext(connectSocket);
		if (!pConnectCtx)
		{
			errCode = -4;
			break;
		}
		int localAddrLen = sizeof(sockaddr_in);
		if (0 != getsockname(connectSocket, (struct sockaddr *)&pConnectCtx->localAddr, &localAddrLen))
		{
			LOG_ERROR("getsockname err:%d", WSAGetLastError());
			errCode = -5;
			break;
		}

		m_lpfnConnectEx = GetConnectExPtr(connectSocket);
		if (!m_lpfnConnectEx)
		{
			errCode = -6;
			break;
		}

		m_lpfnGetAcceptExSockAddrs = GetAcceptExSockaddrsPtr(connectSocket);
		if (!m_lpfnGetAcceptExSockAddrs)
		{
			errCode = -7;
			break;
		}

		if (m_keepaliveParam.keepalive)
		{
			if (!SetKeepAlive(connectSocket, &pConnectCtx->recvIoCtx->overlapped, m_keepaliveParam.time, m_keepaliveParam.interval))
			{
				errCode = -8;
				break;
			}
		}

		memset(&pConnectCtx->remoteAddr, 0, sizeof(sockaddr_in));
		pConnectCtx->remoteAddr.sin_family = AF_INET;
		pConnectCtx->remoteAddr.sin_addr.s_addr = inet_addr(ip.c_str());
		pConnectCtx->remoteAddr.sin_port = htons(port);
		DWORD bytes = 0;
		if (!DoPostConnect(connectSocket, pConnectCtx->connectIoCtx, pConnectCtx->remoteAddr))
		{
			int err = WSAGetLastError();
			if (WSA_IO_PENDING != err)
			{
				LOG_ERROR("post connectex failed, err:%d", err);
				errCode = -9;
				break;
			}
		}

		errCode = 0;
	} while (0);

	if (errCode != 0)
	{
		if (INVALID_SOCKET != connectSocket)
		{
			closesocket(connectSocket);
			connectSocket = INVALID_SOCKET;
		}
		DoClose(pConnectCtx);
	}
	else
	{
		ReleaseSockContext(static_cast<SockContext*>(s->GetSockCtx()));
		s->SetSockCtx(pConnectCtx);
		s->m_sock = connectSocket;
	}
	return errCode;
}

void SelectorIOCP::SetKeepAlive(bool keepalive, int time, int interval)
{
	m_keepaliveParam.keepalive = keepalive;
	m_keepaliveParam.time = time;
	m_keepaliveParam.interval = interval;
}

bool SelectorIOCP::SendData(SockBase* s, const uint8_t* data, int32_t size)
{
	auto pSockCtx = static_cast<SockContext*>(s->GetSockCtx());
	if(nullptr == pSockCtx || pSockCtx->sockIoType == SockIoTypeListen) 
	{
		return false;
	}
	std::lock_guard<std::mutex> lock(pSockCtx->bufLock);
	if (0 == pSockCtx->outBuf.GetBufferLen())
	{
		pSockCtx->outBuf.Write(data, size);
		pSockCtx->sendIoCtx->wsaBuf.buf = (PCHAR)pSockCtx->outBuf.GetBuffer();
		pSockCtx->sendIoCtx->wsaBuf.len = pSockCtx->outBuf.GetBufferLen();

		ePostRes res = ePostRes::PostResFailed;
		if (s->m_sockType == eSockType::SOCK_TYPE_TCP)
		{
			res = DoPostSend(pSockCtx, s->m_sock);
		}
		else
		{
			memset(&pSockCtx->remoteAddr, 0, sizeof(pSockCtx->remoteAddr));
			pSockCtx->remoteAddr.sin_family = AF_INET;
			pSockCtx->remoteAddr.sin_addr.s_addr = inet_addr(s->m_remoteIp.c_str());;
			pSockCtx->remoteAddr.sin_port = htons(s->m_remotePort);
			res = DoPostSendTo(pSockCtx, s->m_sock);
		}

		if (ePostRes::PostResSuccssed != res)
		{
			DoClose(pSockCtx);
			return false;
		}
	}
	else
	{
		AutoBuffer sendBuf;
		sendBuf.Write(data, size);
		pSockCtx->outBufQue.push(sendBuf);
	}

	return true;
}

bool SelectorIOCP::SendData(SockBase* s, const std::string& data)
{
	if (nullptr == s)
	{
		return false;
	}
	return SendData(s, (const uint8_t*)data.c_str(), static_cast<int32_t>(data.length()));
}

bool SelectorIOCP::RecvData(IO_HANDLE pHandle, IoContext* pIoCtx)
{
	return true;
}

DWORD WINAPI SelectorIOCP::Run(LPVOID lpParam)
{
	if (!lpParam)
		return FALSE;
	WorkerThreadParam* pParam = (WorkerThreadParam*)lpParam;
	SelectorIOCP* pIOCP = (SelectorIOCP*)pParam->pIOCP;
	const int threadNum = pParam->nThreadNum;
	const int threadId  = pParam->nThreadId;

	LOG_INFO("worker run No:%d, id:%d", threadNum, threadId);
	while(WAIT_OBJECT_0 != WaitForSingleObject(pIOCP->m_hShutdownEvent, 0))
	{
		DWORD dwBytesTransfered = 0;
		OVERLAPPED* pOverlapped = nullptr;
		SockBase* pSock = nullptr;
		SockContext* pSockCtx = nullptr;
		BOOL ret = GetQueuedCompletionStatus(pIOCP->m_hIOCP, &dwBytesTransfered, (PULONG_PTR)&pSock, 
			&pOverlapped, INFINITE);
		if (!pSock)
		{
			continue;
		}

		//自定义信号
		if(EXIT_SIGNAL == (ULONG_PTR)pSock)
		{
			break;
		}
		else if(PMSG_ACCEPT_CLOSE == (ULONG_PTR)pSock)
		{
			LOG_INFO("PMSG_ACCEPT_CLOSE");
			SockBase *pp = (SockBase*)(ULONG_PTR)pOverlapped;
			pp->onCloseSock();
			continue;
		}
		else if (PMSG_SOCKET_CLOSE == (ULONG_PTR)pSock)
		{
			LOG_INFO("PMSG_SOCKET_CLOSE");
			continue;
		}
		else if (PMSG_USER_DATA == (ULONG_PTR)pSock)
		{
			LOG_INFO("PMSG_USER_DATA");
			continue;
		}

		pSockCtx = static_cast<SockContext*>(pSock->GetSockCtx());
		IoContext* pIoCtx = CONTAINING_RECORD(pOverlapped, IoContext, overlapped);
		if (!pSockCtx || !pIoCtx)
		{
			continue;
		}
		if(ret != TRUE)
		{
			DWORD err = GetLastError();
			auto bHandleRet = pIOCP->HandleIoError(pSock, pSockCtx, pIoCtx, err);
			pIOCP->HandleSocketStatus(pSock, pSockCtx);
			if(!bHandleRet)
			{
				break;
			}
			continue;
		}
		else
		{
			if((0 == dwBytesTransfered) && (ePostType::RECV == pIoCtx->postType || ePostType::SEND == pIoCtx->postType))
			{   
				pIOCP->OnConnectionClosed(pSock);
				pIOCP->DoClose(pSockCtx);
				pSock->onCloseSock();
				continue;
			}
			else
			{
				switch(pIoCtx->postType)
				{
					case ePostType::ACCEPT:
					{
						AcceptIoContext* pAcceptIoCtx = dynamic_cast<AcceptIoContext*>(pIoCtx);
						pIOCP->DoAccept(pSock, pSockCtx, pAcceptIoCtx, dwBytesTransfered);
						break;
					}
					case ePostType::RECV:
					{
						RecvIoContext* pRecvIoCtx = dynamic_cast<RecvIoContext*>(pIoCtx);
						pIOCP->DoRecv(pSock, pSockCtx, pRecvIoCtx, dwBytesTransfered);
						break;
					}
					case ePostType::SEND:
					{
						IoContext* pSendIoCtx = pIoCtx;
						pIOCP->DoSend(pSock, pSockCtx, pSendIoCtx, dwBytesTransfered);
						break;
					}
					case ePostType::CONNECT:
					{
						pIOCP->DoConnect(pSock, pSockCtx, dwBytesTransfered);
						break;
					}
					default:
					{
						LOG_ERROR("Not found PostType:%d", pIoCtx->postType);
						break;
					}
				}
			}
		}
	}
	LOG_INFO("worker exit No:%d", threadNum);
	delete lpParam;
	lpParam = NULL;
	return TRUE;
}

bool SelectorIOCP::HandleIoError(SockBase* s, SockContext* pSockCtx, IoContext* pIoCtx, const DWORD& err)
{
	bool ret = true;
	if(WAIT_TIMEOUT == err)
	{
		if(!IsAlive(s->m_sock))
		{
			LOG_ERROR("client exit exception!");
			OnConnectionClosed(s);
			DoClose(pSockCtx);
		}
		else
		{
			LOG_WARN("time out , retry......");
		}
	}
	else if (ERROR_CONNECTION_ABORTED == err)
	{
		LOG_ERROR("connection aborted!");
		DoClose(pSockCtx);
	}
	else if(ERROR_NETNAME_DELETED == err)
	{
		OnConnection(s, s->m_sock, pSockCtx->sockIoType, err);
		if(!DoClose(pSockCtx))
		{
			LOG_ERROR("check exception!");
		}
	}
	else if (ERROR_OPERATION_ABORTED == err)
	{
		LOG_ERROR("opration aborted!");
		if (!DoClose(pSockCtx))
		{
			LOG_ERROR("check exception!");
		}
	}
	else
	{
		SOCKADDR_IN* pRemoteAddr = &pSockCtx->remoteAddr;
		char remoteAddrBuf[32] = { 0 };
		inet_ntop(AF_INET, &pSockCtx->remoteAddr.sin_addr, remoteAddrBuf, sizeof(remoteAddrBuf));

		SOCKADDR_IN* pLocalAddr = &pSockCtx->localAddr;
		char localAddrBuf[32] = { 0 };
		inet_ntop(AF_INET, &pSockCtx->localAddr.sin_addr, localAddrBuf, sizeof(localAddrBuf));
		if (ERROR_CONNECTION_REFUSED == err)
		{
			LOG_ERROR("remote reject connection ,from %s:%d to %s:%d", localAddrBuf, ntohs(pSockCtx->localAddr.sin_port), remoteAddrBuf, ntohs(pSockCtx->remoteAddr.sin_port));
		}
		else if (ERROR_INVALID_NETNAME == err)
		{
			LOG_ERROR("network name:%s is invalid", remoteAddrBuf);
		}
		else
		{ 
			LOG_ERROR("iocp error, err:%d", err);
			ret = false;
		}
		OnConnection(s, s->m_sock, pSockCtx->sockIoType, err);
		DoClose(pSockCtx);
	}
	return ret;
}

void SelectorIOCP::HandleSocketStatus(SockBase* s, SockContext* pSockCtx)
{
	if(s)
	{
		if(pSockCtx->sockIoType == SockIoTypeListen)
		{
			s->m_acceptCount--;
			if (s->m_acceptCount == 0)
			{
				s->onClear();
			}
		}
	}
}

bool SelectorIOCP::IsAlive(SOCKET sock)
{
	int sent = send(sock, "", 0, 0);
	if(SOCKET_ERROR == sent)
	{
		return false;
	}
	return true;
}

bool SelectorIOCP::DoClose(SockContext* pSockCtx)
{
	if(pSockCtx->sockIoType == SockIoType::SockIoTypeAccept)
	{ 
		m_connectCount--;
		ReleaseSockContext(pSockCtx);
		return true;
	}
	else if(pSockCtx->sockIoType == SockIoType::SockIoTypeListen)
	{
		m_errorCount++;
	}
	else if(pSockCtx->sockIoType == SockIoType::SockIoTypeConnect)
	{
		ReleaseSockContext(pSockCtx);
		return true;
	}
	else
	{
		LOG_ERROR("Unknow SockType :%d", (int)pSockCtx->sockIoType);
	}
	return false;
}

bool SelectorIOCP::DoAccept(SockBase* s, SockContext* pListenSockCtx, AcceptIoContext* pAcceptIoCtx, DWORD dwBytesTransferred)
{
	bool bRet = false;
	do
	{		
		if (m_connectCount >= m_maxConnectionCount)
		{
			LOG_WARN("over max connect: %d", m_maxConnectionCount);
			closesocket(pAcceptIoCtx->acceptSock);
			pAcceptIoCtx->acceptSock = INVALID_SOCKET;
			DoPostAccept(s->m_sock, s->m_sockType, pAcceptIoCtx);
			s->m_acceptCount++;
			bRet = true;
			break;
		}
		m_connectCount++;
		SOCKET acceptSock = pAcceptIoCtx->acceptSock;
		SockContext* pSockCtx = AllocSockContext(acceptSock);

		SOCKADDR_IN* remoteAddr = NULL;
		SOCKADDR_IN* localAddr  = NULL;
		DWORD addrLen = (sizeof(SOCKADDR_IN) + 16);
		int32_t remoteLen = 0, localLen = 0;
		m_lpfnGetAcceptExSockAddrs(pAcceptIoCtx->wsaBuf.buf,
			0,
			addrLen, addrLen, (LPSOCKADDR*)&localAddr, 
			&localLen, (LPSOCKADDR*)&remoteAddr, &remoteLen);
		memcpy(&pSockCtx->remoteAddr, remoteAddr, sizeof(SOCKADDR_IN));

		DoPostAccept(s->m_sock, s->m_sockType, pAcceptIoCtx);
		s->m_acceptCount++;

		if (pAcceptIoCtx->keepalive)
		{
			if (!SetKeepAlive(acceptSock, &pSockCtx->recvIoCtx->overlapped, pAcceptIoCtx->time, pAcceptIoCtx->interval))
			{
				bRet = false;
				break;
			}
		}

		//-->是否交给上层调用
		auto ret = DoPostRecv(pSockCtx, acceptSock);
		if (ePostRes::PostResFailed == ret
			|| ePostRes::PostResInvalidSocket == ret)
		{
			DoClose(pSockCtx);
			bRet = false;
			break;
		}
		SockBase* pConnectSocket = OnConnection(s, acceptSock, pSockCtx->sockIoType, 0);
		if (pConnectSocket == nullptr)
		{
			DoClose(pSockCtx);
			bRet = false;
			break;
		}
		if (!AssociateWithIOCP(pConnectSocket, acceptSock))
		{
			bRet = false;
			break;
		}
		ReleaseSockContext(static_cast<SockContext*>(pConnectSocket->GetSockCtx()));
		pConnectSocket->SetSockCtx(pSockCtx);

		bRet = true;
	}while(0);
	s->m_acceptCount--;
	return bRet;
}

bool SelectorIOCP::DoConnect(SockBase* s, SockContext* pSockCtx, DWORD dwBytesTransferred)
{
#if SelectorDebug
	SOCKADDR_IN* pRemoteAddr = &pSockCtx->remoteAddr;
	char peerAddrBuf[32] = { 0 };
	inet_ntop(AF_INET, &pSockCtx->remoteAddr.sin_addr, peerAddrBuf, sizeof(peerAddrBuf));

	SOCKADDR_IN* pLocalAddr = &pSockCtx->localAddr;
	char localAddrBuf[32] = { 0 };
	inet_ntop(AF_INET, &pSockCtx->localAddr.sin_addr, localAddrBuf, sizeof(localAddrBuf));
	LOG_DEBUG("local:%s:%d connect to %s:%d successful!", localAddrBuf, ntohs(pSockCtx->localAddr.sin_port), peerAddrBuf, ntohs(pSockCtx->remoteAddr.sin_port));
#endif

	OnConnection(s, s->m_sock, pSockCtx->sockIoType, 0);

	ePostRes res = DoPostRecv(pSockCtx, s->m_sock);
	if (ePostRes::PostResFailed == res
		|| ePostRes::PostResInvalidSocket == res)
	{
	}
	else
	{
		return true;
	}

	return false;
}

bool SelectorIOCP::DoRecv(SockBase* s, SockContext* pSockCtx, RecvIoContext* pRecvIoCtx, DWORD dwBytesTransferred)
{
	SOCKADDR_IN* pRemoteAddr = &pSockCtx->remoteAddr;

	LOG_DEBUG("recv:%s", pRecvIoCtx->recvBuf);
	pSockCtx->inBuf.Write(pRecvIoCtx->recvBuf, dwBytesTransferred);
	OnRecvCompleted(s);
	ePostRes res = DoPostRecv(pSockCtx, s->m_sock);
	if (ePostRes::PostResFailed == res
		|| ePostRes::PostResInvalidSocket == res)
	{
		DoClose(pSockCtx);
	}
	return true;
}

bool SelectorIOCP::DoSend(SockBase* s, SockContext* pSockCtx, IoContext* pSendIoCtx, DWORD dwBytesTransferred)
{
	std::lock_guard<std::mutex> lock(pSockCtx->bufLock);
	pSockCtx->outBuf.Remove(dwBytesTransferred);
	if (0 == pSockCtx->outBuf.GetBufferLen())
	{
		OnSendCompleted(pSockCtx);
		pSockCtx->outBuf.Clear();
		if (!pSockCtx->outBufQue.empty())
		{
			//需要优化
			pSockCtx->outBuf.Copy(pSockCtx->outBufQue.front());
			pSockCtx->outBufQue.pop();
		}
		else
		{
			DoClose(pSockCtx);
		}
	}

	if (0 != pSockCtx->outBuf.GetBufferLen())
	{
		pSendIoCtx->wsaBuf.buf = (PCHAR)pSockCtx->outBuf.GetBuffer();
		pSendIoCtx->wsaBuf.len = pSockCtx->outBuf.GetBufferLen();

		ePostRes res = ePostRes::PostResFailed;
		if(s->m_sockType == SOCK_TYPE_TCP)
		{
			res = DoPostSend(pSockCtx, s->m_sock);
		}
		else
		{
			res = DoPostSendTo(pSockCtx, s->m_sock);
		}
		
		if (ePostRes::PostResSuccssed != res)
		{
			DoClose(pSockCtx);
		}
	}
	return true;
}

void SelectorIOCP::PostMsg(PostMsgKey msg, void* ptr)
{
	PostQueuedCompletionStatus(m_hIOCP, 0, msg,(LPOVERLAPPED)(ptr));
}

bool SelectorIOCP::DoPostAccept(SOCKET listenSock, eSockType sockType, AcceptIoContext* pAcceptIoCtx)
{
	do
	{		
		if(INVALID_SOCKET == listenSock)
		{
			LOG_ERROR("listenctx or sock is invalid");
			break;
		}
		pAcceptIoCtx->ResetBuffer();

		pAcceptIoCtx->acceptSock = SetSocketProtocol(sockType);

		if(INVALID_SOCKET == pAcceptIoCtx->acceptSock)
		{
			LOG_ERROR("create accept sock err:%d", WSAGetLastError());
			break;
		}
		DWORD bytes = 0, addrLen = (sizeof(SOCKADDR_IN) + 16);
		WSABUF* pWsaBuf = &pAcceptIoCtx->wsaBuf;
		if(!m_lpfnAcceptEx(listenSock,
			pAcceptIoCtx->acceptSock, pWsaBuf->buf,
			0,
			addrLen, addrLen, &bytes,
			&pAcceptIoCtx->overlapped))
		{
			int err = WSAGetLastError();
			if(WSA_IO_PENDING != err)
			{
				LOG_ERROR("post acceptex failed, err:%d", err);
				break;
			}
		}
		return true;
	} while (0);

	return false;
}

bool SelectorIOCP::DoPostConnect(SOCKET connectSock, ConnectIoContext* pConncetIoCtx, sockaddr_in &addrInfo)
{
	if (INVALID_SOCKET == connectSock)
	{
		LOG_ERROR("connectex or sock is invalid");
		return false;
	}
	pConncetIoCtx->ResetBuffer();
	DWORD bytes = 0, addrLen = (sizeof(SOCKADDR_IN) + 16);

	WSABUF* pWsaBuf = &pConncetIoCtx->wsaBuf;
	if (!m_lpfnConnectEx(connectSock,
		(sockaddr*)&addrInfo,
		sizeof(addrInfo),
		pWsaBuf->buf,
		0,
		&bytes,
		&pConncetIoCtx->overlapped))
	{
		int err = WSAGetLastError();
		if (WSA_IO_PENDING != err)
		{
			LOG_ERROR("post connectex failed, err:%d", err);
			return false;
		}
	}
	//connect++;
	return true;
}

ePostRes SelectorIOCP::DoPostRecv(SockContext* pSockCtx, SOCKET sock)
{
	std::lock_guard<std::mutex> lock(m_postLock);
	if (!pSockCtx)
	{
		return ePostRes::PostResFailed;
	}
	RecvIoContext* pRecvIoCtx = pSockCtx->recvIoCtx;
	if (!pRecvIoCtx)
	{
		return ePostRes::PostResFailed;
	}

	if(INVALID_SOCKET != sock)
	{
		pRecvIoCtx->ResetBuffer();
		DWORD dwFlags = 0, dwBytes = 0;
		int ret = WSARecv(sock,
			&pRecvIoCtx->wsaBuf, 1, &dwBytes, &dwFlags,
			&pRecvIoCtx->overlapped, nullptr);
		if(SOCKET_ERROR == ret)
		{
			int err = WSAGetLastError();
			if(WSA_IO_PENDING != err)
			{
				LOG_ERROR("post WSARecv err :%d", err);
				return ePostRes::PostResFailed;
			}
		}
	}
	else
	{
		return ePostRes::PostResInvalidSocket;
	}
	return ePostRes::PostResSuccssed;
}

ePostRes SelectorIOCP::DoPostSend(SockContext* pSockCtx, SOCKET sock)
{
	ePostRes ret = ePostRes::PostResFailed;
	do
	{
		if (INVALID_SOCKET != sock)
		{
			DWORD dwBytesSent;
			DWORD dwFlags = MSG_PARTIAL;
			int ret = WSASend(sock, &pSockCtx->sendIoCtx->wsaBuf, 1, &dwBytesSent,
				dwFlags, &pSockCtx->sendIoCtx->overlapped, nullptr);
			if (SOCKET_ERROR == ret)
			{
				int err = WSAGetLastError();
				if (WSA_IO_PENDING != err)
				{
					LOG_ERROR("post WSASend err :%d", err);
					ret = ePostRes::PostResFailed;
					break;
				}
			}
		}
		else
		{
			ret = ePostRes::PostResInvalidSocket;
			break;
		}
		ret = ePostRes::PostResSuccssed;
	}while(0);

	return ret;
}

ePostRes SelectorIOCP::DoPostSendTo(SockContext* pSockCtx, SOCKET sock)
{
	ePostRes ret = ePostRes::PostResFailed;
	do
	{
		if (INVALID_SOCKET != sock)
		{
			DWORD dwBytesSent;
			DWORD dwFlags = 0;
			if (WSASendTo(sock, &pSockCtx->sendIoCtx->wsaBuf, 1, &dwBytesSent, dwFlags, (sockaddr*)&pSockCtx->remoteAddr, sizeof(pSockCtx->remoteAddr), &pSockCtx->sendIoCtx->overlapped, nullptr) != 0)
			{
				if (WSAGetLastError() != WSA_IO_PENDING)
				{
					LOG_ERROR("WSASendTo failed and ERRCODE!=ERROR_IO_PENDING, socket=%d, ERRCODE=%d", sock, WSAGetLastError());
					ret = ePostRes::PostResFailed;
					break;
				}
			}
		}
		else
		{
			ret = ePostRes::PostResInvalidSocket;
			break;
		}
		ret = ePostRes::PostResSuccssed;
	}while (0);

	return ret;
}

bool SelectorIOCP::AssociateWithIOCP(SockBase* s, SOCKET sock)
{
	HANDLE hHandle = CreateIoCompletionPort((HANDLE)sock,
		m_hIOCP, (ULONG_PTR)s, 0);
	if(NULL == hHandle)
	{
		LOG_ERROR("bind iocp err:%d" , GetLastError());
		return false;
	}
	return true;
}

void SelectorIOCP::ClearSockCtx()
{
	std::lock_guard<std::mutex> lock(m_sockCtxLock);
	for (size_t i = 0; i < m_freeSockCtxGroup.size(); i++)
	{
		delete m_freeSockCtxGroup[i];
	}
	m_freeSockCtxGroup.clear();
}

SockContext* SelectorIOCP::AllocSockContext(SOCKET sock)
{
	std::lock_guard<std::mutex> lock(m_sockCtxLock);
	SockContext* pSockCtx = nullptr;
	if (m_freeSockCtxGroup.empty())
	{
		pSockCtx = new SockContext(SockIoType::SockIoTypeAccept, sock);
	}
	else
	{
		//定时清理?
		while (m_freeSockCtxGroup.size() > MAX_FREE_CLIENT_CTX)
		{
			auto freeSockIter = m_freeSockCtxGroup.begin();
			delete *freeSockIter;
			*freeSockIter = nullptr;
			freeSockIter = m_freeSockCtxGroup.erase(freeSockIter);
		}
		pSockCtx = m_freeSockCtxGroup.front();
		m_freeSockCtxGroup.pop_front();
	}
	pSockCtx->Reset();
	return pSockCtx;
}

void SelectorIOCP::ReleaseSockContext(SockContext* pSockCtx)
{
	if(pSockCtx)
	{
		//push_back to freeGroup
		std::lock_guard<std::mutex> lock(m_sockCtxLock);
		m_freeSockCtxGroup.emplace_back(pSockCtx);
	}
}

LPFN_ACCEPTEX SelectorIOCP::GetAcceptExPtr(SOCKET sock)
{
	DWORD dwBytes = 0;
	GUID  guidAcceptEx = WSAID_ACCEPTEX;
	LPFN_ACCEPTEX pfnAcceptEx = NULL;
	if (SOCKET_ERROR == WSAIoctl(sock, SIO_GET_EXTENSION_FUNCTION_POINTER,
		&guidAcceptEx, sizeof(guidAcceptEx),
		&pfnAcceptEx, sizeof(pfnAcceptEx), &dwBytes, NULL, NULL))
	{
		LOG_ERROR("Get AcceptEx pointer err:%d", WSAGetLastError());
		return NULL;
	}
	return pfnAcceptEx;
}

LPFN_GETACCEPTEXSOCKADDRS SelectorIOCP::GetAcceptExSockaddrsPtr(SOCKET sock)
{
	DWORD dwBytes = 0;
	GUID  guidGetAcceptExSockAddrs = WSAID_GETACCEPTEXSOCKADDRS;
	LPFN_GETACCEPTEXSOCKADDRS pfnGetAcceptExAddr = NULL;
	if (SOCKET_ERROR == WSAIoctl(sock, SIO_GET_EXTENSION_FUNCTION_POINTER,
		&guidGetAcceptExSockAddrs, sizeof(guidGetAcceptExSockAddrs),
		&pfnGetAcceptExAddr, sizeof(pfnGetAcceptExAddr), &dwBytes, NULL, NULL))
	{
		LOG_ERROR("Get GetAcceptExSockAddrs pointer err:%d" , WSAGetLastError());
		return NULL;
	}
	return pfnGetAcceptExAddr;
}

LPFN_CONNECTEX SelectorIOCP::GetConnectExPtr(SOCKET sock)
{
	DWORD dwBytes = 0;
	GUID  guidGetConnectEx = WSAID_CONNECTEX;
	LPFN_CONNECTEX pfnGetConnectEx = NULL;
	if (SOCKET_ERROR == WSAIoctl(sock, SIO_GET_EXTENSION_FUNCTION_POINTER,
		&guidGetConnectEx, sizeof(guidGetConnectEx),
		&pfnGetConnectEx, sizeof(pfnGetConnectEx), &dwBytes, NULL, NULL))
	{
		LOG_ERROR("Get GetConnectExPtr pointer err:%d", WSAGetLastError());
		return NULL;
	}
	return pfnGetConnectEx;
}

bool SelectorIOCP::SetKeepAlive(SOCKET sock, LPOVERLAPPED lpOverlapped, int time, int interval)
{
	DWORD opt = true;
	int ret = ::setsockopt(sock, SOL_SOCKET, SO_KEEPALIVE, (char*)&opt, sizeof(DWORD));
	if (SOCKET_ERROR == ret)
	{
		LOG_ERROR("setsockopt failed with error:%d", WSAGetLastError());
		return false;
	}
	LPWSAOVERLAPPED pOl = lpOverlapped;

	tcp_keepalive keepAlive;
	keepAlive.onoff = 1;
	keepAlive.keepalivetime = time * 1000;
	keepAlive.keepaliveinterval = interval * 1000;
	DWORD dwBytes;

	ret = WSAIoctl(sock, SIO_KEEPALIVE_VALS,
		&keepAlive, sizeof(tcp_keepalive), NULL, 0,
		&dwBytes, NULL, NULL);
	if (SOCKET_ERROR == ret && WSA_IO_PENDING != WSAGetLastError())
	{
		LOG_ERROR("WSAIoctl failed with error:%d", WSAGetLastError());
		return false;
	}
	return true;
}

SOCKET SelectorIOCP::SetSocketProtocol(eSockType sockType)
{
	switch(sockType)
	{
		case SOCK_TYPE_TCP:
			return WSASocket(AF_INET, SOCK_STREAM, IPPROTO_TCP, nullptr, 0, WSA_FLAG_OVERLAPPED);
		case SOCK_TYPE_UDP:
			return WSASocket(AF_INET, SOCK_DGRAM, IPPROTO_UDP, nullptr, 0, WSA_FLAG_OVERLAPPED);
		default:
		{
			LOG_ERROR("Not supported this socktype:%d", sockType);
			break;
		}
	}
	return INVALID_SOCKET;
}

bool SelectorIOCP::LoadSockLib()
{
	WSADATA wsaData = { 0 };
	const int nRet = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (NO_ERROR != nRet)
	{
		LOG_ERROR("init WinSock  2.2 failed");
		return false;
	}
	return true;
}

void SelectorIOCP::UnloadSocketLib() noexcept
{
	WSACleanup();
}

#endif