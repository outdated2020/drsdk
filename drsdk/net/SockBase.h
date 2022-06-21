#ifndef _SOCK_BASE_H_
#define _SOCK_BASE_H_
#include <string>
#include <atomic>
#include "DRLog.h"
#include "SockDef.h"

class SockHandler;
using namespace drsdk;

enum ConnectStatus
{
	CSUninitialize,
	CSEstablished,
	CSWaitClose,
	CSWaitClear,
};

enum SockIoType
{
	SockIoTypeUnknow = -1,
	SockIoTypeAccept = 0,
	SockIoTypeConnect = 1,
	SockIoTypeListen = 2,
	SockIoTypeBind = 3,
	SockIoTypeKeepAlive = 4,
};

enum SockDeleteFlag
{
	SockDelUninitialize,
	SockDelNomal,
	SockDelNeed,
	SockDelClose
};

class SockBase
{
public:
	SockBase()
		: m_sock(-1)
		, m_timeout(0)
		, m_ip("")
		, m_port(0)
		, m_remoteIp("")
		, m_remotePort(0)
		, m_enable(true)
		, m_sockType(SOCK_TYPE_UNKNOW)
		, m_connectStat(CSUninitialize)
		, m_acceptCount(0)
		, m_pHandler(nullptr)
		, m_pSockCtx(nullptr)
		, m_deleteFlag(SockDelUninitialize)
	{
	}

	SockBase(eSockType type)
		: m_sock(-1)
		, m_timeout(0)
		, m_ip("")
		, m_port(0)
		, m_remoteIp("")
		, m_remotePort(0)
		, m_enable(true)
		, m_sockType(type)
		, m_connectStat(CSUninitialize)
		, m_acceptCount(0)
		, m_pHandler(nullptr)
		, m_pSockCtx(nullptr)
		, m_deleteFlag(SockDelUninitialize)
	{
	}
	virtual ~SockBase()
	{
		
	}
public:
	virtual void CloseTimeout(uint32_t tNow) = 0;
	virtual int  onReadSock() = 0;
	virtual int  onWriteSock() = 0;
	virtual void onError() = 0;
	virtual void onCloseSock() = 0;
	virtual bool CloseSock() = 0;
	virtual void onClear() = 0;
	virtual SockBase* onConnect(uint64_t sock, bool accept) = 0;

	virtual bool SendData(const std::string& data)
	{
		return false;
	}
	virtual bool SendData(const std::string& ip, uint16_t port, const std::string& data)
	{
		return false;
	}
	virtual void SetTimeout(uint32_t ms)
	{
		m_timeout = ms;
	}
	void SetSocketHandler(SockHandler* pHandler)
	{
		m_pHandler = pHandler;
	}
	void SetSockCtx(void* pSockCtx)
	{
		m_pSockCtx = pSockCtx;
	}
	void* GetSockCtx()
	{
		return m_pSockCtx;
	}
	void SetConnectStatus(ConnectStatus stat)
	{
		m_connectStat = stat;
	}
public:
	uint64_t		m_sock;
	uint32_t		m_timeout;
	std::string		m_ip;
	uint16_t		m_port;
	std::string		m_remoteIp;
	uint16_t		m_remotePort;
	bool			m_enable;
	eSockType		m_sockType;
	std::atomic_int m_acceptCount;

	SockHandler* 	m_pHandler;
protected:
	SockDeleteFlag	m_deleteFlag;
	ConnectStatus 	m_connectStat;
private:
	void*			m_pSockCtx;
};

class SockHandler
{
public:
	virtual int SockRead(SockBase*) = 0;
	virtual int SockWrite(SockBase*) = 0;
	virtual void onConnect(SockBase*) = 0;
	virtual int onDataRecv(const char*, int, SockBase*) = 0;
	virtual int onClose(SockBase*) = 0;
};
#endif