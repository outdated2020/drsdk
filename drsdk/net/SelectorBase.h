#ifndef _SELECTOR_BASE_H_
#define _SELECTOR_BASE_H_
#include <string>

#include "SockDef.h"

#define IO_HANDLE void*

#define DEFAULT_MAX_CONNECTION_CNT 10000
#define DEFAULT_TIMEOUT	30
#define DEFAULT_TIMEOUT_INTEVAL 1

enum SockIoType
{
	SockIoTypeUnknow = -1,
	SockIoTypeAccept = 0,
	SockIoTypeConnect = 1,
};

class SelectorBase
{
public:
	SelectorBase(eSockType sockType) : m_sockType(sockType) {};
	virtual ~SelectorBase() {};
public:
	virtual SelectorRes Init() = 0;
	virtual SelectorRes	Uninit() = 0;
	virtual SelectorRes Start() = 0;
	virtual SelectorRes	Stop() = 0;

	virtual void SetKeepAlive(bool keepalive = true, int time = DEFAULT_TIMEOUT, int interval = DEFAULT_TIMEOUT_INTEVAL) = 0;
	virtual short Listen(const std::string& ip, short port, \
		int32_t maxConnectionCnt = DEFAULT_MAX_CONNECTION_CNT, bool tryNext = false, uint8_t tryStep = 1) = 0;
	virtual IO_HANDLE Connect(const std::string& ip, short port, bool async = true) = 0;
	virtual int32_t CloseConnect(IO_HANDLE pHandle) = 0;
	
	virtual bool SendData(IO_HANDLE pHandle, const std::string& data) = 0;

	virtual void OnConnectionClosed(IO_HANDLE pHandle) = 0;
	virtual void OnConnection(IO_HANDLE pHandle, SockIoType sockIoType, int32_t error) = 0;
	virtual void OnRecvCompleted(IO_HANDLE pHandle) = 0;
	virtual void OnSendCompleted(IO_HANDLE pHandle) = 0;
private:
	eSockType m_sockType;
};

#endif