#ifndef _SELECTOR_IOCP_H_
#define _SELECTOR_IOCP_H_
#ifdef _WIN32
#include <WinSock2.h>
#include <MSWSock.h>
#include <ws2tcpip.h>
#include <set>
#include <iostream>
#include <vector>
#include <deque>
#include <queue>
#include <mutex>
#include <algorithm>

#define USE_TCP
#ifdef USE_TCP
#include <mstcpip.h> //tcp_keepalive
#endif

#include "SelectorBase.h"
#include "SelectorIOCPDef.h"

class SelectorIOCP;

struct WorkerThreadParam
{
	SelectorIOCP* pIOCP;
	int nThreadNum;
	int nThreadId;
};

class SelectorIOCP : public SelectorBase
{
public:
    SelectorIOCP();
    ~SelectorIOCP();
public:
	virtual SelectorRes Init();
	virtual SelectorRes	Uninit();
	virtual SelectorRes Start();
	virtual SelectorRes	Stop();

	virtual void SetKeepAlive(bool keepalive, int time, int interval);
    virtual short Listen(const std::string& ip, short port, int32_t maxConnectionCnt, bool tryNext, uint8_t tryStep);
	virtual IO_HANDLE Connect(const std::string& ip, short port, bool async);
	virtual int32_t CloseConnect(IO_HANDLE pHandle);
	
	virtual bool SendData(IO_HANDLE pHandle, const uint8_t* data, int32_t size);
	virtual bool SendData(IO_HANDLE pHandle, const std::string& data);
	virtual bool RecvData(IO_HANDLE pHandle, IoContext* pIoCtx);
public:
    virtual void OnConnectionClosed(IO_HANDLE pHandle)
	{
		if (pHandle)
		{
			SockContext* pSockCtx = (SockContext*)pHandle;
			char peerAddrBuf[32] = { 0 }; //255.255.255.255:36660
			inet_ntop(AF_INET, &pSockCtx->remoteAddr.sin_addr, peerAddrBuf, sizeof(peerAddrBuf));
			LOG(LINFO, "closed peer " << peerAddrBuf << ":" << ntohs(pSockCtx->remoteAddr.sin_port) << " disconnect!");
			static std::atomic<int> disconnect_count = 1;
			LOG(LINFO, "disconnect_count:" << disconnect_count++);
		}
	};
    virtual void OnConnection(IO_HANDLE pHandle, SockIoType sockIoType, int32_t error)
	{
		if(sockIoType != SockIoType::SockIoTypeConnect)
		{
			static std::atomic<int> count = 1;
			static std::atomic<int> err_count = 1;
			if(error == 0)
			{
				LOG(LINFO, "cout:" << count++);
			}
			else
			{
				LOG(LINFO, "err_count:" << err_count++);
			}
		}
		LOG(LINFO, "Handle: " << pHandle << ".sockType:" << sockIoType << " result:" << error);
	};
	virtual void OnRecvCompleted(IO_HANDLE pHandle)
	{
		if(pHandle)
		{
			SockContext* pSockCtx = (SockContext*)pHandle;
			SendData(pSockCtx, pSockCtx->inBuf.GetBuffer(), pSockCtx->inBuf.GetBufferLen());
			pSockCtx->inBuf.Remove(pSockCtx->inBuf.GetBufferLen());
		}
	};
    virtual void OnSendCompleted(IO_HANDLE pHandle){};
protected:
    static DWORD WINAPI Run(LPVOID lpParam);
    bool HandleError(SockContext* pSockCtx, const DWORD& err);
    bool IsAlive(SOCKET s);
    bool DoClose(SockContext* pSockCtx);
    bool DoAccept(AcceptIoContext* pAcceptIoCtx, DWORD dwBytesTransferred);
	bool DoConnect(SockContext* pSockCtx, DWORD dwBytesTransferred);
    bool DoRecv(SockContext* pSockCtx, RecvIoContext* pRecvIoCtx, DWORD dwBytesTransferred);
	bool DoSend(SockContext* pSockCtx, IoContext* pSendIoCtx, DWORD dwBytesTransferred);

    bool DoPostAccept(AcceptIoContext* pAcceptIoCtx);
	bool DoPostConnect(SockContext* pSockCtx, ConnectIoContext* pConncetIoCtx, sockaddr_in &addrInfo);
    ePostRes DoPostRecv(SockContext* pSockCtx);
	ePostRes DoPostSend(SockContext* pSockCtx);
    bool AssociateWithIOCP(SockContext* pSockCtx);

    void AddClientCtx(SockContext* pSockCtx);
    void RemoveClientCtx(SockContext* pSockCtx);
    void ClearClientCtx();
	SockContext* AllocClientContext(SOCKET sock);
	void ReleaseClientContext(SockContext* pSockCtx);

	SockContext* AllocServerContext();
	void AddServerCtx(SockContext* pSockCtx);
	void RemoveServerCtx(SockContext* pSockCtx);
	void ClearServerCtx();
	LPFN_ACCEPTEX				GetAcceptExPtr(SockContext* pSocketCtx);
	LPFN_GETACCEPTEXSOCKADDRS   GetAcceptExSockaddrsPtr(SockContext* pSocketCtx);
	LPFN_CONNECTEX				GetConnectExPtr(SockContext* pSocketCtx);

	bool SetKeepAlive(SockContext* pConnClient, LPOVERLAPPED lpOverlapped, int time = 1, int interval = 1);
private:
    bool LoadSockLib();
	void UnloadSocketLib() noexcept;
private:
    std::atomic<int64_t>        m_connectCount;
    std::atomic<int64_t>        m_errorCount;
    std::atomic<int64_t>        m_acceptPostCount;      
    int32_t                     m_nCpuThreadNums;
	int32_t						m_maxConnectionCount;
	short						m_listenPort;
    bool                        m_bStart;
    bool                        m_bIsInit;
    HANDLE                      m_hIOCP;
    HANDLE                      m_hShutdownEvent;
    HANDLE*                     m_phWorkerThreads;

    std::deque<SockContext*>	m_clientCtxGroup;
	std::deque<SockContext*>	m_freeClientCtxGroup;
	std::deque<SockContext*>	m_serverCtxGroup;
	std::deque<SockContext*>	m_freeServerCtxGroup;
	std::vector<AcceptIoContext*> m_acceptIoCtxList;
	std::mutex					m_serverCtxLock;
    std::mutex                  m_clientCtxLock;
	std::mutex					m_postLock;
	SockKeepAliveParam			m_keepaliveParam;
    SockContext*                m_pListenCtx;
    LPFN_GETACCEPTEXSOCKADDRS   m_lpfnGetAcceptExSockAddrs;
    LPFN_ACCEPTEX               m_lpfnAcceptEx;
	LPFN_CONNECTEX				m_lpfnConnectEx;
};

#endif
#endif