#ifndef _UDP_SOCK_H_
#define _UDP_SOCK_H_

#ifdef _WIN32

#else
#include<sys/socket.h>
#include<unistd.h>
#endif

#include "SockBase.h"
#include "SelectorBase.h"

class UdpSocket : public SockBase
{
public:
	UdpSocket();
	virtual ~UdpSocket();
public:
	short Bind(const std::string& ip, short port, bool tryNext);
	short Bind(const std::string& ip, short port, int32_t maxConnectionCnt, bool tryNext, uint8_t tryStep);
	virtual bool SendData(const std::string& ip, uint16_t port, const std::string& data);

	virtual bool CloseSock();
	virtual void onClear();
	virtual void CloseTimeout(uint32_t tNow) {};
	virtual void onError() {};
	virtual void onCloseSock();
protected:
	static UdpSocket* AllocSocket()
	{
		return new UdpSocket;
	}
	static void DestorySocket(UdpSocket* s)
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