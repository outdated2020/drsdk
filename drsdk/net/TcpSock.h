#ifndef _TCP_SOCK_H_
#define _TCP_SOCK_H_

#include "SockBase.h"
#include "SelectorBase.h"
#ifdef _WIN32
#include "iocp/SelectorIOCP.h"
#else
#endif
class TcpSocket : public SockBase
{
public:
	TcpSocket();
	virtual ~TcpSocket();
public:
	void SetKeepAlive(bool keepalive = true, int time = DEFAULT_TIMEOUT, int interval = DEFAULT_TIMEOUT_INTEVAL);
	short Listen(const std::string& ip, short port, bool tryNext);
	short Listen(const std::string& ip, short port, int32_t maxConnectionCnt, bool tryNext, uint8_t tryStep);
	IO_HANDLE Connect(const std::string& ip, short port, bool async = true);
	int32_t CloseConnect(IO_HANDLE pHandle);
private:
	SelectorBase* m_selector;
};

#endif 