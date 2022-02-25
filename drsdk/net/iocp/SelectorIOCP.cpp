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
    , m_pListenCtx(NULL)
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
    if(m_pListenCtx)
    {
        delete m_pListenCtx;
        m_pListenCtx = NULL;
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
	ClearServerCtx();
    delete [] m_phWorkerThreads;
    m_phWorkerThreads = nullptr;
    m_bStart = false;

	for_each(m_acceptIoCtxList.begin(), m_acceptIoCtxList.end(),
		[](AcceptIoContext* pAcceptIoCtx)
	{
		int ret = CancelIoEx((HANDLE)pAcceptIoCtx->acceptSock,
			&pAcceptIoCtx->overlapped);
		if (0 == ret)
		{
			int err = WSAGetLastError();
			switch (err)
			{
			case ERROR_NOT_FOUND:
				//has exited
				break;
			default:
				LOG(LERROR, "CancelIoEx failed with error: " << WSAGetLastError());
				break;
			}
		}
		closesocket(pAcceptIoCtx->acceptSock);
		pAcceptIoCtx->acceptSock = INVALID_SOCKET;

		while (!HasOverlappedIoCompleted(&pAcceptIoCtx->overlapped) && ret != 0)
			Sleep(1);

		delete pAcceptIoCtx;
	});
	m_acceptIoCtxList.clear();
	return SELECTOR_SUCCESS;
}

short SelectorIOCP::Listen(const std::string& ip, short port, int32_t maxConnectionCnt, bool tryNext, uint8_t tryStep)
{
	int errCode = 0;
    m_pListenCtx = new SockContext(SockIoType::SockIoTypeAccept);
	do
	{
#ifdef USE_TCP
		m_pListenCtx->sock = WSASocket(AF_INET, SOCK_STREAM, 
			IPPROTO_TCP, nullptr, 0, WSA_FLAG_OVERLAPPED);
#else
		m_pListenCtx->sock = WSASocket(AF_INET, SOCK_DGRAM, IPPROTO_UDP, nullptr, 0, WSA_FLAG_OVERLAPPED);
#endif   
		if(INVALID_SOCKET == m_pListenCtx->sock)
		{
			LOG(LERROR, "WSASocket err: " << WSAGetLastError());
			errCode = -1;
			break;
		}

		if(nullptr == CreateIoCompletionPort((HANDLE)m_pListenCtx->sock, m_hIOCP, (ULONG_PTR)m_pListenCtx, 0))
		{
			LOG(LERROR, "bind iocp err: " << WSAGetLastError());
			errCode = -1;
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
			if (SOCKET_ERROR == bind(m_pListenCtx->sock, (struct sockaddr *) &localAddress, sizeof(localAddress)))
			{
				if (tryNext)
					continue;
				else
				{
					errCode = -1;
					break;
				}
			}
			break;
		}
		if (0 != errCode)
		{
			break;
		}
		memcpy(&m_pListenCtx->localAddr, &localAddress, sizeof(SOCKADDR_IN));
		//listen
		if(SOCKET_ERROR == listen(m_pListenCtx->sock, SOMAXCONN))
		{
			LOG(LERROR, "listen err:" << WSAGetLastError());
			errCode = -1;
			break;
		}
		LOG(LINFO, "listen ip:" << ip << ", port:" << m_listenPort);
		m_lpfnAcceptEx = GetAcceptExPtr(m_pListenCtx);
		if (!m_lpfnAcceptEx)
		{
			errCode = -1;
			break;
		}
	

		m_lpfnGetAcceptExSockAddrs = GetAcceptExSockaddrsPtr(m_pListenCtx);
		if (!m_lpfnGetAcceptExSockAddrs)
		{
			errCode = -1;
			break;
		}

		for(auto i = 0; i < MAX_POST_ACCEPT; i++)
		{
			AcceptIoContext* pAcceptIoCtx = new AcceptIoContext;
			pAcceptIoCtx->keepalive = m_keepaliveParam.keepalive ;
			pAcceptIoCtx->time = m_keepaliveParam.time ;
			pAcceptIoCtx->interval = m_keepaliveParam.interval ;
			m_acceptIoCtxList.emplace_back(pAcceptIoCtx);
			if (!DoPostAccept(pAcceptIoCtx))
			{
				errCode = -1;
				break;
			}
		}
	} while (0);

	if(0 != errCode)
	{
		delete m_pListenCtx;
		m_pListenCtx = nullptr;
		return -1;
	}
    return m_listenPort;
}

IO_HANDLE SelectorIOCP::Connect(const std::string& ip, short port, bool async)
{
	int errCode = -1;
	auto pConnectCtx = AllocServerContext();
	do
	{
#ifdef USE_TCP
		pConnectCtx->sock = WSASocket(AF_INET, SOCK_STREAM, IPPROTO_TCP, nullptr, 0, WSA_FLAG_OVERLAPPED);
#else
		pConnectCtx->sock = WSASocket(AF_INET, SOCK_DGRAM, IPPROTO_UDP, nullptr, 0, WSA_FLAG_OVERLAPPED);
#endif
		if (INVALID_SOCKET == pConnectCtx->sock)
		{
			LOG(LERROR, "WSASocket err:" << WSAGetLastError());
			break;
		}

		if (NULL == CreateIoCompletionPort((HANDLE)pConnectCtx->sock, m_hIOCP, (ULONG_PTR)pConnectCtx, 0))
		{
			LOG(LERROR, "bind iocp err:" << WSAGetLastError());
			break;
		}

		sockaddr_in localAddr;
		memset(&localAddr, 0, sizeof(sockaddr_in));
		localAddr.sin_family = AF_INET;
		localAddr.sin_addr.s_addr = htonl(ADDR_ANY);
		localAddr.sin_port = htons(0);
		if (SOCKET_ERROR == bind(pConnectCtx->sock, (struct sockaddr *)&localAddr, sizeof(localAddr)))
		{
			break;
		}

		int localAddrLen = sizeof(sockaddr_in);
		if (0 != getsockname(pConnectCtx->sock, (struct sockaddr *)&pConnectCtx->localAddr, &localAddrLen))
		{
			LOG(LERROR, "WSASocket err:" << WSAGetLastError());
			break;
		}


		m_lpfnConnectEx = GetConnectExPtr(pConnectCtx);
		if (!m_lpfnConnectEx)
		{
			break;
		}

		m_lpfnGetAcceptExSockAddrs = GetAcceptExSockaddrsPtr(pConnectCtx);
		if (!m_lpfnGetAcceptExSockAddrs)
		{
			break;
		}
		if (m_keepaliveParam.keepalive)
		{
			if (!SetKeepAlive(pConnectCtx, &pConnectCtx->recvIoCtx->overlapped, m_keepaliveParam.time, m_keepaliveParam.interval))
			{
				break;
			}
		}
		sockaddr_in serverAddr;
		memset(&serverAddr, 0, sizeof(sockaddr_in));
		serverAddr.sin_family = AF_INET;
		serverAddr.sin_addr.s_addr = inet_addr(ip.c_str());
		serverAddr.sin_port = htons(port);
		memcpy(&pConnectCtx->remoteAddr, &serverAddr, sizeof(SOCKADDR_IN));
		DWORD bytes = 0;
		if (!DoPostConnect(pConnectCtx, pConnectCtx->connectIoCtx, serverAddr))
		{
			int err = WSAGetLastError();
			if (WSA_IO_PENDING != err)
			{
				LOG(LERROR, "post connectex failed, err:" << err);
				break;
			}
		}
		errCode = 0;
	} while (0);
	if (errCode != 0)
	{
		delete pConnectCtx;
		pConnectCtx = nullptr;
		return nullptr;
	}
	//如何清理
	AddServerCtx(pConnectCtx);
	return (void*)pConnectCtx;
}

int32_t SelectorIOCP::CloseConnect(IO_HANDLE pHandle)
{
	if (!pHandle)
	{
		return -1;
	}
	SockContext* pSockCtx = (SockContext*)pHandle;
	if (pSockCtx->sockIoType == SockIoType::SockIoTypeAccept)
	{
		RemoveClientCtx(pSockCtx);
	}
	else if (pSockCtx->sockIoType == SockIoType::SockIoTypeConnect)
	{
		RemoveServerCtx(pSockCtx);
	}
	else
	{
		return -2;
	}
	return 0;
}

void SelectorIOCP::SetKeepAlive(bool keepalive, int time, int interval)
{
	m_keepaliveParam.keepalive = keepalive;
	m_keepaliveParam.time = time;
	m_keepaliveParam.interval = interval;
}

bool SelectorIOCP::SendData(IO_HANDLE pHandle, const uint8_t* data, int32_t size)
{
	if (!pHandle)
	{
		return false;
	}
	SockContext* pSockCtx = (SockContext*)pHandle;
	AutoBuffer sendBuf;
	sendBuf.Write(data, size);
	std::lock_guard<std::mutex> lock(pSockCtx->bufLock);
	if (0 == pSockCtx->outBuf.GetBufferLen())
	{
		pSockCtx->ioCtxCount++;
		pSockCtx->outBuf.Copy(sendBuf);
		pSockCtx->sendIoCtx->wsaBuf.buf = (PCHAR)pSockCtx->outBuf.GetBuffer();
		pSockCtx->sendIoCtx->wsaBuf.len = pSockCtx->outBuf.GetBufferLen();

		ePostRes res = DoPostSend(pSockCtx);
		if (ePostRes::PostResSuccssed != res)
		{
			DoClose(pSockCtx);
			ReleaseClientContext(pSockCtx);
			return false;
		}
	}
	else
	{
		pSockCtx->outBufQue.push(sendBuf);
	}

	return true;
}

bool SelectorIOCP::SendData(IO_HANDLE pHandle, const std::string& data)
{
	if (!pHandle)
	{
		return false;
	}
	SockContext* pSockCtx = (SockContext*)pHandle;
	LOG(LDEBUG, "SendData(): s=" << pSockCtx << ", data:" << data);
	return SendData(pSockCtx, (const uint8_t*)data.c_str(), static_cast<int32_t>(data.length()));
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
        OVERLAPPED* pOverlapped = NULL;
        SockContext* pSockCtx= NULL;
        BOOL ret = GetQueuedCompletionStatus(pIOCP->m_hIOCP, &dwBytesTransfered, (PULONG_PTR)&pSockCtx, 
            &pOverlapped, INFINITE);
        IoContext* pIoCtx = CONTAINING_RECORD(pOverlapped, IoContext, overlapped);
		if (!pSockCtx || !pIoCtx)
		{
			continue;
		}
        if(EXIT_SIGNAL == (ULONG_PTR)pSockCtx)
        {
            break;
        }
        if(ret != TRUE)
        {
            DWORD err = GetLastError();
            if(!pIOCP->HandleError(pSockCtx, err))
            {
                break;
            }
            continue;
        }
        else
        {
            if((0 == dwBytesTransfered) && 
                (ePostType::RECV == pIoCtx->postType || ePostType::SEND == pIoCtx->postType))
            {   
				//暂时处理
				if (ePostType::RECV == pIoCtx->postType  && pSockCtx->recvIoCtx->firstPostRecv)
				{
					pSockCtx->recvIoCtx->firstPostRecv = false;
					continue;
				}
				pIOCP->OnConnectionClosed(pSockCtx);
				pIOCP->DoClose(pSockCtx);
                continue;
            }
            else
            {
                switch(pIoCtx->postType)
                {
                    case ePostType::ACCEPT:
                    {
						AcceptIoContext* pAcceptIoCtx = (AcceptIoContext*)pOverlapped;
                        pIOCP->DoAccept(pAcceptIoCtx, dwBytesTransfered);
                        break;
                    }
                    case ePostType::RECV:
                    {
						RecvIoContext* pRecvIoCtx = (RecvIoContext*)pOverlapped;
                        pIOCP->DoRecv(pSockCtx, pRecvIoCtx, dwBytesTransfered);
                        break;
                    }
                    case ePostType::SEND:
                    {
						IoContext* pSendIoCtx = (IoContext*)pOverlapped;
                        pIOCP->DoSend(pSockCtx, pSendIoCtx, dwBytesTransfered);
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

bool SelectorIOCP::HandleError(SockContext* pSockCtx, const DWORD& err)
{
	bool ret = true;
    if(WAIT_TIMEOUT == err)
    {
        if(!IsAlive(pSockCtx->sock))
        {
			LOG(LERROR, "client exit exception!");
            OnConnectionClosed(pSockCtx);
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
		OnConnection((void*)pSockCtx, pSockCtx->sockIoType, err);
        if(!DoClose(pSockCtx))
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
		OnConnection((void*)pSockCtx, pSockCtx->sockIoType, err);
        DoClose(pSockCtx);
    }
	return ret;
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
		if(pSockCtx != m_pListenCtx)
		{
			m_connectCount--;
			RemoveClientCtx(pSockCtx);
			return true;
		}
		m_errorCount++;
	}
	else if(pSockCtx->sockIoType == SockIoType::SockIoTypeConnect)
	{
		RemoveServerCtx(pSockCtx);
		return true;
	}
	else
	{
		LOG(LERROR, "Unknow SockType :" << (int)pSockCtx->sockIoType);
	}
    return false;
}

bool SelectorIOCP::DoAccept(AcceptIoContext* pAcceptIoCtx, DWORD dwBytesTransferred)
{
	if (m_connectCount >= m_maxConnectionCount)
	{
		LOG(LWARN, "over max connect: " << m_maxConnectionCount);
		closesocket(pAcceptIoCtx->acceptSock);
		pAcceptIoCtx->acceptSock = INVALID_SOCKET;
		DoPostAccept(pAcceptIoCtx);
		return true;
	}
	m_connectCount++;
    m_acceptPostCount--;
	SockContext* pSockCtx = AllocClientContext(pAcceptIoCtx->acceptSock);

	if (!AssociateWithIOCP(pSockCtx))
	{
		return false;
	}


    SOCKADDR_IN* remoteAddr = NULL;
    SOCKADDR_IN* localAddr  = NULL;
    DWORD addrLen = (sizeof(SOCKADDR_IN) + 16);
    int32_t remoteLen = 0, localLen = 0;
    m_lpfnGetAcceptExSockAddrs(pAcceptIoCtx->wsaBuf.buf,
        0,
        addrLen, addrLen, (LPSOCKADDR*)&localAddr, 
        &localLen, (LPSOCKADDR*)&remoteAddr, &remoteLen);
	memcpy(&pSockCtx->remoteAddr, remoteAddr, sizeof(SOCKADDR_IN));

	DoPostAccept(pAcceptIoCtx);

	AddClientCtx(pSockCtx);

	if (pAcceptIoCtx->keepalive)
	{
		if (!SetKeepAlive(pSockCtx, &pSockCtx->recvIoCtx->overlapped, pAcceptIoCtx->time, pAcceptIoCtx->interval))
		{
			return false;
		}
	}
	OnConnection((void*)pSockCtx, pSockCtx->sockIoType, 0);
    
	auto ret = DoPostRecv(pSockCtx);
	if (ePostRes::PostResFailed == ret
		|| ePostRes::PostResInvalidSocket == ret)
	{
		DoClose(pSockCtx);
		ReleaseClientContext(pSockCtx);
	}
    return true;
}

bool SelectorIOCP::DoConnect(SockContext* pSockCtx, DWORD dwBytesTransferred)
{
	SOCKADDR_IN* pRemoteAddr = &pSockCtx->remoteAddr;
	char peerAddrBuf[32] = { 0 }; 
	inet_ntop(AF_INET, &pSockCtx->remoteAddr.sin_addr, peerAddrBuf, sizeof(peerAddrBuf));

	SOCKADDR_IN* pLocalAddr = &pSockCtx->localAddr;
	char localAddrBuf[32] = { 0 };
	inet_ntop(AF_INET, &pSockCtx->localAddr.sin_addr, localAddrBuf, sizeof(localAddrBuf));
	/*std::cout << "local:" << localAddrBuf << ":" << ntohs(pSockCtx->localAddr.sin_port) << \
		" connect to " << peerAddrBuf << ":" << ntohs(pSockCtx->remoteAddr.sin_port) << " successful!" << std::endl;*/
	OnConnection((void*)pSockCtx, pSockCtx->sockIoType, 0);
	//if(IsAlive(pSockCtx->sock))
	//{
	ePostRes res = DoPostRecv(pSockCtx);
	if (ePostRes::PostResFailed == res
		|| ePostRes::PostResInvalidSocket == res)
	{
	}
	else
	{
		return true;
	}
	//}

	RemoveServerCtx(pSockCtx);
	return false;
}

bool SelectorIOCP::DoRecv(SockContext* pSockCtx, RecvIoContext* pRecvIoCtx, DWORD dwBytesTransferred)
{
    SOCKADDR_IN* pRemoteAddr = &pSockCtx->remoteAddr;
    
	LOG(LDEBUG, "recv:" << pRecvIoCtx->recvBuf);
	pSockCtx->inBuf.Write(pRecvIoCtx->recvBuf, dwBytesTransferred);
	OnRecvCompleted(pSockCtx);
	ePostRes res = DoPostRecv(pSockCtx);
	if (ePostRes::PostResFailed == res
		|| ePostRes::PostResInvalidSocket == res)
	{
		DoClose(pSockCtx);
		ReleaseClientContext(pSockCtx);
	}
	return true;
}

bool SelectorIOCP::DoSend(SockContext* pSockCtx, IoContext* pSendIoCtx, DWORD dwBytesTransferred)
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

		ePostRes res = DoPostSend(pSockCtx);
		if (ePostRes::PostResSuccssed != res)
		{
			DoClose(pSockCtx);
			ReleaseClientContext(pSockCtx);
		}
	}
	return true;
}

bool SelectorIOCP::DoPostAccept(AcceptIoContext* pAcceptIoCtx)
{
    if(NULL == m_pListenCtx || INVALID_SOCKET == m_pListenCtx->sock)
    {
		LOG(LERROR, "listenctx or sock is invalid");
        return false;
    }
	pAcceptIoCtx->ResetBuffer();
#ifdef USE_TCP
	pAcceptIoCtx->acceptSock = WSASocket(AF_INET, SOCK_STREAM, IPPROTO_TCP, NULL, 0, WSA_FLAG_OVERLAPPED);
#else
	pAcceptIoCtx->acceptSock = WSASocket(AF_INET, SOCK_DGRAM, IPPROTO_UDP, NULL, 0, WSA_FLAG_OVERLAPPED);
#endif
    if(INVALID_SOCKET == pAcceptIoCtx->acceptSock)
    {
		LOG(LERROR, "create accept sock err" << WSAGetLastError());
        return false;
    }
    DWORD bytes = 0, addrLen = (sizeof(SOCKADDR_IN) + 16);
    WSABUF* pWsaBuf = &pAcceptIoCtx->wsaBuf;
    if(!m_lpfnAcceptEx(m_pListenCtx->sock, 
		pAcceptIoCtx->acceptSock, pWsaBuf->buf,
        0,
        addrLen, addrLen, &bytes,
        &pAcceptIoCtx->overlapped))
    {
        int err = WSAGetLastError();
        if(WSA_IO_PENDING != err)
        {
			LOG(LERROR, "post acceptex failed, err:" << err);
            return false;
        }
    }
    m_acceptPostCount++;
    return true;
}

bool SelectorIOCP::DoPostConnect(SockContext* pSockCtx, ConnectIoContext* pConncetIoCtx, sockaddr_in &addrInfo)
{
	if (NULL == pSockCtx || INVALID_SOCKET == pSockCtx->sock)
	{
		LOG(LERROR, "connectex or sock is invalid");
		return false;
	}
	pConncetIoCtx->ResetBuffer();
	DWORD bytes = 0, addrLen = (sizeof(SOCKADDR_IN) + 16);

	WSABUF* pWsaBuf = &pConncetIoCtx->wsaBuf;
	if (!m_lpfnConnectEx(pSockCtx->sock,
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
			LOG(LERROR, "post connectex failed, err:" << err);
			return false;
		}
	}
	//connect++;
	return true;
}

ePostRes SelectorIOCP::DoPostRecv(SockContext* pSockCtx)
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

	if(INVALID_SOCKET != pSockCtx->sock)
	{
		pRecvIoCtx->ResetBuffer();
		DWORD dwFlags = 0, dwBytes = 0;
		int ret = WSARecv(pSockCtx->sock,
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

ePostRes SelectorIOCP::DoPostSend(SockContext* pSockCtx)
{
	IoContext* pSendIoCtx = pSockCtx->sendIoCtx;

	if (INVALID_SOCKET != pSockCtx->sock)
	{
		DWORD dwBytesSent;
		DWORD dwFlags = MSG_PARTIAL;
		int ret = WSASend(pSockCtx->sock, &pSendIoCtx->wsaBuf, 1, &dwBytesSent,
			dwFlags, &pSendIoCtx->overlapped, nullptr);
		if (SOCKET_ERROR == ret)
		{
			int err = WSAGetLastError();
			if (WSA_IO_PENDING != err)
			{
				LOG(LERROR, "post WSASend err : " << err);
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

bool SelectorIOCP::AssociateWithIOCP(SockContext* pSockCtx)
{
    HANDLE hHandle = CreateIoCompletionPort((HANDLE)pSockCtx->sock, 
        m_hIOCP, (ULONG_PTR)pSockCtx, 0);
    if(NULL == hHandle)
    {
		LOG(LERROR, "bind iocp err:" << GetLastError());
        DoClose(pSockCtx);
        return false;
    }
    return true;
}

void SelectorIOCP::AddClientCtx(SockContext* pSockCtx)
{
    std::lock_guard<std::mutex> lock(m_clientCtxLock);
    auto iter = std::find(m_clientCtxGroup.begin(), m_clientCtxGroup.end(), pSockCtx);
    if(iter == m_clientCtxGroup.end())
    {
        m_clientCtxGroup.push_back(pSockCtx);
    }
}

void SelectorIOCP::RemoveClientCtx(SockContext* pSockCtx)
{
    std::lock_guard<std::mutex> lock(m_clientCtxLock);
    auto iter = std::find(m_clientCtxGroup.begin(), m_clientCtxGroup.end(), pSockCtx);
    if(iter != m_clientCtxGroup.end())
    {
		iter = m_clientCtxGroup.erase(iter);

		pSockCtx->ioCtxCount = 0;
		m_freeClientCtxGroup.emplace_back(pSockCtx);
    }
}

void SelectorIOCP::ClearClientCtx()
{
    std::lock_guard<std::mutex> lock(m_clientCtxLock);
    for(size_t i = 0; i < m_clientCtxGroup.size(); i++)
    {
        delete m_clientCtxGroup[i];
    }
    m_clientCtxGroup.clear();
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
		pSockClientCtx->ioCtxCount = 0;
		if (INVALID_SOCKET != pSockClientCtx->sock)
		{
			closesocket(pSockClientCtx->sock);
			pSockClientCtx->sock = INVALID_SOCKET;
		}
		pSockClientCtx->sock = sock;
	}
	pSockClientCtx->Reset();
	return pSockClientCtx;
}

void SelectorIOCP::ReleaseClientContext(SockContext* pSockCtx)
{
	pSockCtx->ioCtxCount--;
	if (pSockCtx->ioCtxCount <= 0)
	{
		//push_back to freeGroup
		RemoveClientCtx(pSockCtx);
	}
}

SockContext* SelectorIOCP::AllocServerContext()
{
	std::lock_guard<std::mutex> lock(m_serverCtxLock);
	SockContext* pSockServerCtx = nullptr;
	if (m_freeServerCtxGroup.empty())
	{
		pSockServerCtx = new SockContext(SockIoType::SockIoTypeConnect);
	}
	else
	{
		//定时清理?
		while (m_freeServerCtxGroup.size() > MAX_FREE_SERVER_CTX)
		{
			auto freeServerIter = m_freeServerCtxGroup.begin();
			delete *freeServerIter;
			*freeServerIter = nullptr;
			freeServerIter = m_freeServerCtxGroup.erase(freeServerIter);
		}
		pSockServerCtx = m_freeServerCtxGroup.front();
		m_freeServerCtxGroup.pop_front();
		pSockServerCtx->ioCtxCount = 0;
		if (INVALID_SOCKET != pSockServerCtx->sock)
		{
			closesocket(pSockServerCtx->sock);
			pSockServerCtx->sock = INVALID_SOCKET;
		}
	}
	pSockServerCtx->Reset();
	return pSockServerCtx;
}

void SelectorIOCP::AddServerCtx(SockContext* pSockCtx)
{
	std::lock_guard<std::mutex> lock(m_serverCtxLock);
	auto iter = std::find(m_serverCtxGroup.begin(), m_serverCtxGroup.end(), pSockCtx);
	if (iter == m_serverCtxGroup.end())
	{
		m_serverCtxGroup.push_back(pSockCtx);
	}
}


void SelectorIOCP::RemoveServerCtx(SockContext* pSockCtx)
{
	std::lock_guard<std::mutex> lock(m_serverCtxLock);
	auto iter = std::find(m_serverCtxGroup.begin(), m_serverCtxGroup.end(), pSockCtx);
	if (iter != m_serverCtxGroup.end())
	{
		auto pDelSockCtx = (*iter);
		iter = m_serverCtxGroup.erase(iter);

		if(INVALID_SOCKET != pDelSockCtx->sock)
		{
			closesocket(pDelSockCtx->sock);
			pDelSockCtx->sock = INVALID_SOCKET;
		}
		m_freeServerCtxGroup.push_back(pSockCtx);
	}
}

void SelectorIOCP::ClearServerCtx()
{
	std::lock_guard<std::mutex> lock(m_serverCtxLock);
	for (size_t i = 0; i < m_serverCtxGroup.size(); i++)
	{
		delete m_serverCtxGroup[i];
	}
	m_serverCtxGroup.clear();
	for (size_t i = 0; i < m_freeServerCtxGroup.size(); i++)
	{
		delete m_freeServerCtxGroup[i];
	}
	m_freeServerCtxGroup.clear();
}

LPFN_ACCEPTEX SelectorIOCP::GetAcceptExPtr(SockContext* pSocketCtx)
{
	if (!pSocketCtx)
	{
		return NULL;
	}
	DWORD dwBytes = 0;
	GUID  guidAcceptEx = WSAID_ACCEPTEX;
	LPFN_ACCEPTEX pfnAcceptEx = NULL;
	if (SOCKET_ERROR == WSAIoctl(pSocketCtx->sock, SIO_GET_EXTENSION_FUNCTION_POINTER,
		&guidAcceptEx, sizeof(guidAcceptEx),
		&pfnAcceptEx, sizeof(pfnAcceptEx), &dwBytes, NULL, NULL))
	{
		LOG(LERROR, "Get AcceptEx pointer err:" << WSAGetLastError());
		return NULL;
	}
	return pfnAcceptEx;
}

LPFN_GETACCEPTEXSOCKADDRS SelectorIOCP::GetAcceptExSockaddrsPtr(SockContext* pSocketCtx)
{
	if (!pSocketCtx)
	{
		return NULL;
	}
	DWORD dwBytes = 0;
	GUID  guidGetAcceptExSockAddrs = WSAID_GETACCEPTEXSOCKADDRS;
	LPFN_GETACCEPTEXSOCKADDRS pfnGetAcceptExAddr = NULL;
	if (SOCKET_ERROR == WSAIoctl(pSocketCtx->sock, SIO_GET_EXTENSION_FUNCTION_POINTER,
		&guidGetAcceptExSockAddrs, sizeof(guidGetAcceptExSockAddrs),
		&pfnGetAcceptExAddr, sizeof(pfnGetAcceptExAddr), &dwBytes, NULL, NULL))
	{
		LOG(LERROR, "Get GetAcceptExSockAddrs pointer err:" << WSAGetLastError());
		return NULL;
	}
	return pfnGetAcceptExAddr;
}

LPFN_CONNECTEX SelectorIOCP::GetConnectExPtr(SockContext* pSocketCtx)
{
	if (!pSocketCtx)
	{
		return NULL;
	}
	DWORD dwBytes = 0;
	GUID  guidGetConnectEx = WSAID_CONNECTEX;
	LPFN_CONNECTEX pfnGetConnectEx = NULL;
	if (SOCKET_ERROR == WSAIoctl(pSocketCtx->sock, SIO_GET_EXTENSION_FUNCTION_POINTER,
		&guidGetConnectEx, sizeof(guidGetConnectEx),
		&pfnGetConnectEx, sizeof(pfnGetConnectEx), &dwBytes, NULL, NULL))
	{
		LOG(LERROR, "Get GetConnectExPtr pointer err:" << WSAGetLastError());
		return NULL;
	}
	return pfnGetConnectEx;
}

bool SelectorIOCP::SetKeepAlive(SockContext* pSockCtx, LPOVERLAPPED lpOverlapped, int time, int interval)
{
	DWORD opt = true;
	int ret = ::setsockopt(pSockCtx->sock, SOL_SOCKET, SO_KEEPALIVE, (char*)&opt, sizeof(DWORD)); 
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

	ret = WSAIoctl(pSockCtx->sock, SIO_KEEPALIVE_VALS,
		&keepAlive, sizeof(tcp_keepalive), NULL, 0,
		&dwBytes, pOl, NULL);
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