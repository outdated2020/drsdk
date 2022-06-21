#ifndef _SELECTOR_IOCP_H_
#define _SELECTOR_IOCP_H_
#ifdef _WIN32
#include <iostream>
#include <WinSock2.h>
#include <MSWSock.h>
#include <ws2tcpip.h>
#include <set>
#include <map>
#include <vector>
#include <deque>
#include <queue>
#include <mutex>
#include <algorithm>

#include <mstcpip.h> //tcp_keepalive

#include "SelectorBase.h"
#include "SelectorIOCPDef.h"

#define SelectorDebug 1

class SelectorIOCP;

struct WorkerThreadParam
{
	SelectorIOCP* pIOCP;
	int nThreadNum;
	int nThreadId;
};

class SelectorIOCP : public SelectorBase , public Singleton<SelectorIOCP>
{
public:
	friend Singleton<SelectorIOCP>;
	~SelectorIOCP();
private:
	SelectorIOCP();
public:
	virtual SelectorRes Init();
	virtual SelectorRes	Uninit();
	virtual SelectorRes Start();
	virtual SelectorRes	Stop();

	virtual void SetKeepAlive(bool keepalive, int time, int interval);
	virtual short Listen(SockBase* s, const std::string& ip, short port, int32_t maxConnectionCnt, bool tryNext, uint8_t tryStep);
	virtual int32_t Connect(SockBase* s, const std::string& ip, short port, bool async);
	
	virtual bool SendData(SockBase* s, const uint8_t* data, int32_t size);
	virtual bool SendData(SockBase* s, const std::string& data);
	virtual bool RecvData(IO_HANDLE pHandle, IoContext* pIoCtx);
public:
	virtual void OnConnectionClosed(SockBase* s)
	{
		SockContext* pSockCtx = static_cast<SockContext*>(s->GetSockCtx());
		char peerAddrBuf[32] = { 0 }; //255.255.255.255:36660
		inet_ntop(AF_INET, &pSockCtx->remoteAddr.sin_addr, peerAddrBuf, sizeof(peerAddrBuf));
		LOG_DEBUG("closed peer %s:%d disconnect!",peerAddrBuf, ntohs(pSockCtx->remoteAddr.sin_port));
		static std::atomic<int> disconnect_count = 1;
		LOG_INFO("closed peer %s:%d disconnect!",peerAddrBuf, ntohs(pSockCtx->remoteAddr.sin_port));
		LOG_DEBUG("disconnect_count:%d", disconnect_count++);
	}
	virtual SockBase* OnConnection(SockBase* s, uint64_t socket, SockIoType sockIoType, int32_t error)
	{
		return s->onConnect(socket, sockIoType == SockIoTypeAccept);
	}
	virtual void OnRecvCompleted(SockBase* s)
	{
		//if(s->m_pHandler)
		//{
		//	s->m_pHandler->onDataRecv();
		//}
	}
	virtual void OnSendCompleted(IO_HANDLE pHandle){}
protected:
	static DWORD WINAPI Run(LPVOID lpParam);
	bool HandleIoError(SockBase* s, SockContext* pSockCtx, IoContext* pIoCtx, const DWORD& err);
	void HandleSocketStatus(SockBase* s, SockContext* pSockCtx);
	bool IsAlive(SOCKET s);
	bool DoClose(SockContext* pSockCtx);
	bool DoAccept(SockBase* s, SockContext* pListenSockCtx, AcceptIoContext* pAcceptIoCtx, DWORD dwBytesTransferred);
	bool DoConnect(SockBase* s, SockContext* pSockCtx, DWORD dwBytesTransferred);
	bool DoRecv(SockBase* s, SockContext* pSockCtx, RecvIoContext* pRecvIoCtx, DWORD dwBytesTransferred);
	bool DoSend(SockBase* s, SockContext* pSockCtx, IoContext* pSendIoCtx, DWORD dwBytesTransferred);

	void PostMsg(PostMsgKey msg,  void* ptr);

	bool DoPostAccept(SOCKET listenSock, eSockType sockType, AcceptIoContext* pAcceptIoCtx);
	bool DoPostConnect(SOCKET connectSock, ConnectIoContext* pConncetIoCtx, sockaddr_in &addrInfo);
	ePostRes DoPostRecv(SockContext* pSockCtx, SOCKET sock);
	ePostRes DoPostSend(SockContext* pSockCtx, SOCKET sock);
	ePostRes DoPostSendTo(SockContext* pSockCtx, SOCKET sock);
	bool AssociateWithIOCP(SockBase* s, SOCKET sock);

	void ClearSockCtx();
	SockContext* AllocSockContext(SOCKET sock);
	void ReleaseSockContext(SockContext* pSockCtx);

	LPFN_ACCEPTEX				GetAcceptExPtr(SOCKET sock);
	LPFN_GETACCEPTEXSOCKADDRS	GetAcceptExSockaddrsPtr(SOCKET sock);
	LPFN_CONNECTEX				GetConnectExPtr(SOCKET sock);

	bool SetKeepAlive(SOCKET sock, LPOVERLAPPED lpOverlapped, int time = 1, int interval = 1);
	SOCKET SetSocketProtocol(eSockType sockType);
private:
	bool LoadSockLib();
	void UnloadSocketLib() noexcept;
private:
	std::atomic<int64_t>		m_connectCount;
	std::atomic<int64_t>		m_errorCount;
	std::atomic<int64_t>		m_acceptPostCount;
	int32_t						m_nCpuThreadNums;
	int32_t						m_maxConnectionCount;
	short						m_listenPort;
	bool						m_bStart;
	bool						m_bIsInit;
	HANDLE						m_hIOCP;
	HANDLE						m_hShutdownEvent;
	HANDLE*						m_phWorkerThreads;

	std::deque<SockContext*>	m_freeSockCtxGroup;
	std::mutex					m_sockCtxLock;
	std::mutex					m_postLock;
	SockKeepAliveParam			m_keepaliveParam;
	LPFN_GETACCEPTEXSOCKADDRS	m_lpfnGetAcceptExSockAddrs;
	LPFN_ACCEPTEX				m_lpfnAcceptEx;
	LPFN_CONNECTEX				m_lpfnConnectEx;
};

#endif
#endif