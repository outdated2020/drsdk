#include "TcpSock.h"

TcpSocket::TcpSocket()
	: m_selector(nullptr)
{
#ifdef _WIN32
	m_selector = new SelectorIOCP(SOCK_TYPE_TCP);
#else

#endif
}

TcpSocket::~TcpSocket()
{
	if(m_selector)
	{
		delete m_selector;
		m_selector = nullptr;
	}
}

void TcpSocket::SetKeepAlive(bool keepalive, int time, int interval)
{
	return m_selector->SetKeepAlive(keepalive, time, interval);
}

short TcpSocket::Listen(const std::string& ip, short port, bool tryNext)
{
	return this->Listen(ip, port, DEFAULT_MAX_CONNECTION_CNT, tryNext, 1);
}

short TcpSocket::Listen(const std::string& ip, short port, int32_t maxConnectionCnt, bool tryNext, uint8_t tryStep)
{
	return m_selector->Listen(ip, port, maxConnectionCnt, tryNext, tryStep);
}

IO_HANDLE TcpSocket::Connect(const std::string& ip, short port, bool async = true)
{
	return m_selector->Connect(ip, port, async);
}

int32_t TcpSocket::CloseConnect(IO_HANDLE pHandle)
{
	return m_selector->CloseConnect(pHandle);
}