#ifndef _SELECTOR_BASE_H_
#define _SELECTOR_BASE_H_
#include <string>

#include "SockBase.h"
#include "SockDef.h"
#include "Singleton.h"

#define IO_HANDLE void*

#define DEFAULT_MAX_CONNECTION_CNT 10000
#define DEFAULT_TIMEOUT	30
#define DEFAULT_TIMEOUT_INTEVAL 1

enum PostMsgKey
{
	PMSG_ACCEPT_CLOSE = 1,
	PMSG_SOCKET_CLOSE,
	PMSG_USER_DATA,
};

class SelectorBase 
{
public:
	SelectorBase() {};
	virtual ~SelectorBase() {};
public:
	virtual SelectorRes Init() = 0;
	virtual SelectorRes	Uninit() = 0;
	virtual SelectorRes Start() = 0;
	virtual SelectorRes	Stop() = 0;

	virtual void SetKeepAlive(bool keepalive = true, int time = DEFAULT_TIMEOUT, int interval = DEFAULT_TIMEOUT_INTEVAL) = 0;
	virtual short Listen(SockBase* s, const std::string& ip, short port, \
		int32_t maxConnectionCnt = DEFAULT_MAX_CONNECTION_CNT, bool tryNext = false, uint8_t tryStep = 1) = 0;
	virtual IO_HANDLE Connect(const std::string& ip, short port, bool async = true) = 0;
	virtual int32_t DisconnectConnect(SockBase* s) = 0;
	virtual void PostMsg(PostMsgKey msg, void* ptr) = 0;
	
	virtual bool SendData(SockBase* s, const std::string& data) = 0;

	virtual void OnConnectionClosed(SockBase* s) = 0;
	virtual SockBase* OnConnection(SockBase* s, uint64_t socket, SockIoType sockIoType, int32_t error) = 0;
	virtual void OnRecvCompleted(SockBase* s) = 0;
	virtual void OnSendCompleted(IO_HANDLE pHandle) = 0;
};

#endif