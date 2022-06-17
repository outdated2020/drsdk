#ifndef _TCP_SOCK_H_
#define _TCP_SOCK_H_

#ifdef _WIN32

#else
#include<sys/socket.h>
#include<unistd.h>
#endif

#include "SockBase.h"
#include "SelectorBase.h"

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

	virtual SockBase* onConnect(uint64_t sock, bool accept);

	virtual bool CloseSock();
	virtual void onClear();
	virtual void CloseTimeout(uint32_t tNow) {};
	virtual int  onReadSock() { return 0; };
	virtual int  onWriteSock() { return 0; };
	virtual void onError() {};
	virtual void onCloseSock();
	virtual int  SendBin(uint32_t ip, uint16_t port, const std::string& data) { return 0; };
protected:
	static TcpSocket* AllocSocket()
	{
		return new TcpSocket;
	}
	static void DestorySocket(TcpSocket* s)
	{
		if(s)
		{
			delete s;
			s = nullptr;
		}
	}
private:
	SelectorBase* 	m_selector;
};

#endif 