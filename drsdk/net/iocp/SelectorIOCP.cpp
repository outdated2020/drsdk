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
		LOG(LERROR, "Create IOCP failed:" << WSAGetLastError());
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
		LOG(LERROR, "Please init at first");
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
	ClearClientCtx();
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
	SockContext* pListenCtx = new SockContext(SockIoTypeListen);
	do
	{
		if (SOCK_TYPE_TCP == s->m_sockType)
		{
			ListenSocket = WSASocket(AF_INET, SOCK_STREAM, IPPROTO_TCP, nullptr, 0, WSA_FLAG_OVERLAPPED);
		}
		else
		{
			ListenSocket = WSASocket(AF_INET, SOCK_DGRAM, IPPROTO_UDP, nullptr, 0, WSA_FLAG_OVERLAPPED);
		}

		if(INVALID_SOCKET == ListenSocket)
		{
			LOG(LERROR, "WSASocket err: " << WSAGetLastError());
			errCode = -2;
			break;
		}

		if(nullptr == CreateIoCompletionPort((HANDLE)ListenSocket, m_hIOCP, (ULONG_PTR)s, 0))
		{
			LOG(LERROR, "bind iocp err: " << WSAGetLastError());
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
		//listen
		if(SOCKET_ERROR == listen(ListenSocket, SOMAXCONN))
		{
			LOG(LERROR, "listen err:" << WSAGetLastError());
			errCode = -5;
			break;
		}
		LOG(LINFO, "listen ip:" << ip << ", port:" << m_listenPort);
		s->m_connectStat = ConnectStatus::CSEstablished;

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
			pListenCtx->acceptIoCtxList.emplace_back(pAcceptIoCtx);
			if (!DoPostAccept(pListenCtx, ListenSocket, s->m_sockType, pAcceptIoCtx))
			{
				errCode = -8;
				break;
			}
			s->m_acceptCount++;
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

	ReleaseClientContext(static_cast<SockContext*>(s->GetSockCtx()));
	s->SetSockCtx(pListenCtx);
	s->m_sock = ListenSocket;
	return m_listenPort;
}

IO_HANDLE SelectorIOCP::Connect(const std::string& ip, short port, bool async)
{
	return nullptr;
	//int errCode = -1;
	//auto pConnectCtx = AllocServerContext();
	//do
	//{
	//	//IPPROTO ipproto = SOCK_TYPE_TCP == m_sockType ? IPPROTO_TCP : IPPROTO_UDP;
	//	pConnectCtx->sock = WSASocket(AF_INET, SOCK_STREAM, IPPROTO_TCP, nullptr, 0, WSA_FLAG_OVERLAPPED);

	//	if (INVALID_SOCKET == pConnectCtx->sock)
	//	{
	//		LOG(LERROR, "WSASocket err:" << WSAGetLastError());
	//		break;
	//	}

	//	if (NULL == CreateIoCompletionPort((HANDLE)pConnectCtx->sock, m_hIOCP, (ULONG_PTR)pConnectCtx, 0))
	//	{
	//		LOG(LERROR, "bind iocp err:" << WSAGetLastError());
	//		break;
	//	}

	//	sockaddr_in localAddr;
	//	memset(&localAddr, 0, sizeof(sockaddr_in));
	//	localAddr.sin_family = AF_INET;
	//	localAddr.sin_addr.s_addr = htonl(ADDR_ANY);
	//	localAddr.sin_port = htons(0);
	//	if (SOCKET_ERROR == bind(pConnectCtx->sock, (struct sockaddr *)&localAddr, sizeof(localAddr)))
	//	{
	//		break;
	//	}

	//	int localAddrLen = sizeof(sockaddr_in);
	//	if (0 != getsockname(pConnectCtx->sock, (struct sockaddr *)&pConnectCtx->localAddr, &localAddrLen))
	//	{
	//		LOG(LERROR, "WSASocket err:" << WSAGetLastError());
	//		break;
	//	}


	//	m_lpfnConnectEx = GetConnectExPtr(pConnectCtx->sock);
	//	if (!m_lpfnConnectEx)
	//	{
	//		break;
	//	}

	//	m_lpfnGetAcceptExSockAddrs = GetAcceptExSockaddrsPtr(pConnectCtx->sock);
	//	if (!m_lpfnGetAcceptExSockAddrs)
	//	{
	//		break;
	//	}
	//	if (m_keepaliveParam.keepalive)
	//	{
	//		if (!SetKeepAlive(pConnectCtx, &pConnectCtx->recvIoCtx->overlapped, m_keepaliveParam.time, m_keepaliveParam.interval))
	//		{
	//			break;
	//		}
	//	}
	//	sockaddr_in serverAddr;
	//	memset(&serverAddr, 0, sizeof(sockaddr_in));
	//	serverAddr.sin_family = AF_INET;
	//	serverAddr.sin_addr.s_addr = inet_addr(ip.c_str());
	//	serverAddr.sin_port = htons(port);
	//	memcpy(&pConnectCtx->remoteAddr, &serverAddr, sizeof(SOCKADDR_IN));
	//	DWORD bytes = 0;
	//	if (!DoPostConnect(pConnectCtx, pConnectCtx->connectIoCtx, serverAddr))
	//	{
	//		int err = WSAGetLastError();
	//		if (WSA_IO_PENDING != err)
	//		{
	//			LOG(LERROR, "post connectex failed, err:" << err);
	//			break;
	//		}
	//	}
	//	errCode = 0;
	//} while (0);
	//if (errCode != 0)
	//{
	//	delete pConnectCtx;
	//	pConnectCtx = nullptr;
	//	return nullptr;
	//}
	////如何清理
	//AddServerCtx(pConnectCtx);
	//return (void*)pConnectCtx;
}

int32_t SelectorIOCP::DisconnectConnect(SockBase* s)
{	
	SockContext* pSockCtx = static_cast<SockContext*>(s->GetSockCtx());
	if(pSockCtx == nullptr)
	{
		return -1;
	}
	if (pSockCtx->sockIoType == SockIoType::SockIoTypeListen)
	{
		auto iter = pSockCtx->acceptIoCtxList.begin();
		while (iter != pSockCtx->acceptIoCtxList.end())
		{
			closesocket((*iter)->acceptSock);
			iter++;
		}
	}
	while(1)
	{
		if (pSockCtx->sendIoCtx->GetRefCnt() == 0)
		{
			shutdown(s->m_sock, SHUTDOWN_FORCE_SELF);
			break;
		}
	}

	// if (pSockCtx->sockIoType == SockIoType::SockIoTypeAccept)
	// {
	// 	RemoveClientCtx(pSockCtx);
	// }
	// else if (pSockCtx->sockIoType == SockIoType::SockIoTypeConnect)
	// {
	// 	RemoveServerCtx(pSockCtx);
	// }
	// else
	// {
	// 	return -2;
	// }
	return 0;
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
		//pSockCtx->ioCtxCount++;
		pSockCtx->outBuf.Write(data, size);
		pSockCtx->sendIoCtx->wsaBuf.buf = (PCHAR)pSockCtx->outBuf.GetBuffer();
		pSockCtx->sendIoCtx->wsaBuf.len = pSockCtx->outBuf.GetBufferLen();

		//auto ret = PostQueuedCompletionStatus(m_hIOCP, size, (ULONG_PTR)pSockCtx, &pSockCtx->sendIoCtx->overlapped);
		//if(ret != TRUE)
		//{
		//	DoClose(pSockCtx);
		//	ReleaseClientContext(pSockCtx);
		//	return false;
		//}
		 ePostRes res = DoPostSend(pSockCtx, s->m_sock);
		 if (ePostRes::PostResSuccssed != res)
		 {
		 	DoClose(pSockCtx);
		 	ReleaseClientContext(pSockCtx);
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

	LOG(LINFO, "worker run No:" << threadNum << ", id:" << threadId);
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
			LOG(LINFO, "PMSG_ACCEPT_CLOSE");
			SockBase *pp = (SockBase*)(ULONG_PTR)pOverlapped;
			pp->onCloseSock();
			continue;
		}
		else if (PMSG_SOCKET_CLOSE == (ULONG_PTR)pSock)
		{
			LOG(LINFO, "PMSG_SOCKET_CLOSE");
			continue;
		}
		else if (PMSG_USER_DATA == (ULONG_PTR)pSock)
		{
			LOG(LINFO, "PMSG_USER_DATA");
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
						pIOCP->DoConnect(pSockCtx, dwBytesTransfered);
						break;
					}
					default:
					{
						LOG(LERROR, "Not found PostType:" << pIoCtx->postType);
						break;
					}
				}
			}
		}
	}
	LOG(LINFO, "worker exit No:" << threadNum);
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
			LOG(LERROR, "client exit exception!");
			OnConnectionClosed(s);
			DoClose(pSockCtx);
		}
		else
		{
			LOG(LWARN, "time out , retry......");
		}
	}
	else if (ERROR_CONNECTION_ABORTED == err)
	{
		LOG(LERROR, "connection aborted!");
		DoClose(pSockCtx);
	}
	else if(ERROR_NETNAME_DELETED == err)
	{
		OnConnection(pSockCtx->pUser, s->m_sock, pSockCtx->sockIoType, err);
		if(!DoClose(pSockCtx))
		{
			LOG(LERROR, "check exception!");
		}
	}
	else if (ERROR_OPERATION_ABORTED == err)
	{
		LOG(LERROR, "opration aborted!");
		if (!DoClose(pSockCtx))
		{
			LOG(LERROR, "check exception!");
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
			LOG(LERROR, "remote reject connection ,from " << localAddrBuf << ":" << ntohs(pSockCtx->localAddr.sin_port) \
				<< " to " << remoteAddrBuf << ":" << ntohs(pSockCtx->remoteAddr.sin_port));
		}
		else
		{ 
			LOG(LERROR, "iocp error, err:" << err);
			ret = false;
		}
		OnConnection(pSockCtx->pUser, s->m_sock, pSockCtx->sockIoType, err);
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
		ReleaseClientContext(pSockCtx);
		return true;
	}
	else if(pSockCtx->sockIoType == SockIoType::SockIoTypeListen)
	{
		m_errorCount++;
	}
	else if(pSockCtx->sockIoType == SockIoType::SockIoTypeConnect)
	{
		ReleaseClientContext(pSockCtx);
		return true;
	}
	else
	{
		LOG(LERROR, "Unknow SockType :" << (int)pSockCtx->sockIoType);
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
			LOG(LWARN, "over max connect: " << m_maxConnectionCount);
			closesocket(pAcceptIoCtx->acceptSock);
			pAcceptIoCtx->acceptSock = INVALID_SOCKET;
			DoPostAccept(pListenSockCtx, s->m_sock, s->m_sockType, pAcceptIoCtx);
			s->m_acceptCount++;
			bRet = true;
			break;
		}
		m_connectCount++;
		SOCKET acceptSock = pAcceptIoCtx->acceptSock;
		SockContext* pSockCtx = AllocClientContext(acceptSock);

		SOCKADDR_IN* remoteAddr = NULL;
		SOCKADDR_IN* localAddr  = NULL;
		DWORD addrLen = (sizeof(SOCKADDR_IN) + 16);
		int32_t remoteLen = 0, localLen = 0;
		m_lpfnGetAcceptExSockAddrs(pAcceptIoCtx->wsaBuf.buf,
			0,
			addrLen, addrLen, (LPSOCKADDR*)&localAddr, 
			&localLen, (LPSOCKADDR*)&remoteAddr, &remoteLen);
		memcpy(&pSockCtx->remoteAddr, remoteAddr, sizeof(SOCKADDR_IN));

		DoPostAccept(pListenSockCtx, s->m_sock, s->m_sockType, pAcceptIoCtx);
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
			ReleaseClientContext(pSockCtx);
			bRet = false;
			break;
		}
		SockBase* pConnectSocket = OnConnection(s, acceptSock, pSockCtx->sockIoType, 0);
		if (pConnectSocket == nullptr)
		{
			DoClose(pSockCtx);
			ReleaseClientContext(pSockCtx);
			bRet = false;
			break;
		}
		if (!AssociateWithIOCP(pConnectSocket, acceptSock))
		{
			bRet = false;
			break;
		}
		ReleaseClientContext(static_cast<SockContext*>(pConnectSocket->GetSockCtx()));
		pConnectSocket->SetSockCtx(pSockCtx);

		bRet = true;
	}while(0);
	s->m_acceptCount--;
	return bRet;
}

bool SelectorIOCP::DoConnect(SockContext* pSockCtx, DWORD dwBytesTransferred)
{
	//SOCKADDR_IN* pRemoteAddr = &pSockCtx->remoteAddr;
	//char peerAddrBuf[32] = { 0 }; 
	//inet_ntop(AF_INET, &pSockCtx->remoteAddr.sin_addr, peerAddrBuf, sizeof(peerAddrBuf));

	//SOCKADDR_IN* pLocalAddr = &pSockCtx->localAddr;
	//char localAddrBuf[32] = { 0 };
	//inet_ntop(AF_INET, &pSockCtx->localAddr.sin_addr, localAddrBuf, sizeof(localAddrBuf));
	///*std::cout << "local:" << localAddrBuf << ":" << ntohs(pSockCtx->localAddr.sin_port) << \
	//	" connect to " << peerAddrBuf << ":" << ntohs(pSockCtx->remoteAddr.sin_port) << " successful!" << std::endl;*/
	//OnConnection(pSockCtx->pUser, pSockCtx->sock, pSockCtx->sockIoType, 0);
	////if(IsAlive(pSockCtx->sock))
	////{
	//ePostRes res = DoPostRecv(pSockCtx);
	//if (ePostRes::PostResFailed == res
	//	|| ePostRes::PostResInvalidSocket == res)
	//{
	//}
	//else
	//{
	//	return true;
	//}
	////}

	//RemoveServerCtx(pSockCtx);
	return false;
}

bool SelectorIOCP::DoRecv(SockBase* s, SockContext* pSockCtx, RecvIoContext* pRecvIoCtx, DWORD dwBytesTransferred)
{
	SOCKADDR_IN* pRemoteAddr = &pSockCtx->remoteAddr;

	LOG(LDEBUG, "recv:" << pRecvIoCtx->recvBuf);
	pSockCtx->inBuf.Write(pRecvIoCtx->recvBuf, dwBytesTransferred);
	OnRecvCompleted(pSockCtx->pUser);
	ePostRes res = DoPostRecv(pSockCtx, s->m_sock);
	if (ePostRes::PostResFailed == res
		|| ePostRes::PostResInvalidSocket == res)
	{
		DoClose(pSockCtx);
		ReleaseClientContext(pSockCtx);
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
			ReleaseClientContext(pSockCtx);
		}
	}

	if (0 != pSockCtx->outBuf.GetBufferLen())
	{
		pSendIoCtx->wsaBuf.buf = (PCHAR)pSockCtx->outBuf.GetBuffer();
		pSendIoCtx->wsaBuf.len = pSockCtx->outBuf.GetBufferLen();

		ePostRes res = DoPostSend(pSockCtx, s->m_sock);
		if (ePostRes::PostResSuccssed != res)
		{
			DoClose(pSockCtx);
			ReleaseClientContext(pSockCtx);
		}
	}
	pSockCtx->sendIoCtx->UnRefIo();
	return true;
}

void SelectorIOCP::PostMsg(PostMsgKey msg,  void* ptr)
{
	PostQueuedCompletionStatus(m_hIOCP, 0, msg,(LPOVERLAPPED)(ptr));
}

bool SelectorIOCP::DoPostAccept(SockContext* pListenSockCtx, SOCKET ListenSock, eSockType sockType, AcceptIoContext* pAcceptIoCtx)
{
	pAcceptIoCtx->AddIoRef();
	do
	{		
		if(!pListenSockCtx || INVALID_SOCKET == ListenSock)
		{
			LOG(LERROR, "listenctx or sock is invalid");
			break;
		}
		pAcceptIoCtx->ResetBuffer();
		if (SOCK_TYPE_TCP == sockType)
		{
			pAcceptIoCtx->acceptSock = WSASocket(AF_INET, SOCK_STREAM, IPPROTO_TCP, nullptr, 0, WSA_FLAG_OVERLAPPED);
		}
		else
		{
			pAcceptIoCtx->acceptSock = WSASocket(AF_INET, SOCK_DGRAM, IPPROTO_UDP, nullptr, 0, WSA_FLAG_OVERLAPPED);
		}

		if(INVALID_SOCKET == pAcceptIoCtx->acceptSock)
		{
			LOG(LERROR, "create accept sock err" << WSAGetLastError());
			break;
		}
		DWORD bytes = 0, addrLen = (sizeof(SOCKADDR_IN) + 16);
		WSABUF* pWsaBuf = &pAcceptIoCtx->wsaBuf;
		if(!m_lpfnAcceptEx(ListenSock,
			pAcceptIoCtx->acceptSock, pWsaBuf->buf,
			0,
			addrLen, addrLen, &bytes,
			&pAcceptIoCtx->overlapped))
		{
			int err = WSAGetLastError();
			if(WSA_IO_PENDING != err)
			{
				LOG(LERROR, "post acceptex failed, err:" << err);
				break;
			}
		}
		return true;
	} while (0);

	pAcceptIoCtx->UnRefIo();
	return false;
}

bool SelectorIOCP::DoPostConnect(SockContext* pSockCtx, ConnectIoContext* pConncetIoCtx, sockaddr_in &addrInfo)
{
	//if (NULL == pSockCtx || INVALID_SOCKET == pSockCtx->sock)
	//{
	//	LOG(LERROR, "connectex or sock is invalid");
	//	return false;
	//}
	//pConncetIoCtx->ResetBuffer();
	//DWORD bytes = 0, addrLen = (sizeof(SOCKADDR_IN) + 16);

	//WSABUF* pWsaBuf = &pConncetIoCtx->wsaBuf;
	//if (!m_lpfnConnectEx(pSockCtx->sock,
	//	(sockaddr*)&addrInfo,
	//	sizeof(addrInfo),
	//	pWsaBuf->buf,
	//	0,
	//	&bytes,
	//	&pConncetIoCtx->overlapped))
	//{
	//	int err = WSAGetLastError();
	//	if (WSA_IO_PENDING != err)
	//	{
	//		LOG(LERROR, "post connectex failed, err:" << err);
	//		return false;
	//	}
	//}
	////connect++;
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
				LOG(LERROR, "post WSARecv err : " << err);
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
					LOG(LERROR, "post WSASend err : " << err);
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

bool SelectorIOCP::AssociateWithIOCP(SockBase* s, SOCKET sock)
{
	HANDLE hHandle = CreateIoCompletionPort((HANDLE)sock,
		m_hIOCP, (ULONG_PTR)s, 0);
	if(NULL == hHandle)
	{
		LOG(LERROR, "bind iocp err:" << GetLastError());
		//DoClose(pSockCtx);
		return false;
	}
	return true;
}

void SelectorIOCP::ClearClientCtx()
{
	std::lock_guard<std::mutex> lock(m_clientCtxLock);
	for (size_t i = 0; i < m_freeClientCtxGroup.size(); i++)
	{
		delete m_freeClientCtxGroup[i];
	}
	m_freeClientCtxGroup.clear();
}

SockContext* SelectorIOCP::AllocClientContext(SOCKET sock)
{
	std::lock_guard<std::mutex> lock(m_clientCtxLock);
	SockContext* pSockClientCtx = nullptr;
	if (m_freeClientCtxGroup.empty())
	{
		pSockClientCtx = new SockContext(SockIoType::SockIoTypeAccept, sock);
	}
	else
	{
		//定时清理?
		while (m_freeClientCtxGroup.size() > MAX_FREE_CLIENT_CTX)
		{
			auto freeClientIter = m_freeClientCtxGroup.begin();
			delete *freeClientIter;
			*freeClientIter = nullptr;
			freeClientIter = m_freeClientCtxGroup.erase(freeClientIter);
		}
		pSockClientCtx = m_freeClientCtxGroup.front();
		m_freeClientCtxGroup.pop_front();
		//pSockClientCtx->ioCtxCount = 0;
		//if (INVALID_SOCKET != pSockClientCtx->sock)
		//{
		//	closesocket(pSockClientCtx->sock);
		//	pSockClientCtx->sock = INVALID_SOCKET;
		//}
		//pSockClientCtx->sock = sock;
	}
	pSockClientCtx->Reset();
	return pSockClientCtx;
}

void SelectorIOCP::ReleaseClientContext(SockContext* pSockCtx)
{
	if(pSockCtx)
	{
		//push_back to freeGroup
		std::lock_guard<std::mutex> lock(m_clientCtxLock);
		m_freeClientCtxGroup.emplace_back(pSockCtx);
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
		LOG(LERROR, "Get AcceptEx pointer err:" << WSAGetLastError());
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
		LOG(LERROR, "Get GetAcceptExSockAddrs pointer err:" << WSAGetLastError());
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
		LOG(LERROR, "Get GetConnectExPtr pointer err:" << WSAGetLastError());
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
		LOG(LERROR, "setsockopt failed with error: " << WSAGetLastError());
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
		LOG(LERROR, "WSAIoctl failed with error: " << WSAGetLastError());
		return false;
	}
	return true;
}

bool SelectorIOCP::LoadSockLib()
{
	WSADATA wsaData = { 0 };
	const int nRet = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (NO_ERROR != nRet)
	{
		LOG(LERROR, "init WinSock  2.2 failed");
		return false;
	}
	return true;
}

void SelectorIOCP::UnloadSocketLib() noexcept
{
	WSACleanup();
}

#endif