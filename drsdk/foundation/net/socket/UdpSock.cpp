#include "UdpSock.h"

#ifdef _WIN32
#include "iocp/SelectorIOCP.h"
#else

#endif

UdpSocket::UdpSocket()
	: SockBase(SOCK_TYPE_UDP)
	, m_selector(nullptr)
{
#ifdef _WIN32
	m_selector = SelectorIOCP::GetInstance();
#else

#endif
	m_selector->Init();
	m_selector->Start();
}

UdpSocket::~UdpSocket()
{
	CloseSock();
}

short UdpSocket::Bind(const std::string& ip, short port, bool tryNext)
{
	return Bind(ip, port, DEFAULT_MAX_CONNECTION_CNT, tryNext, 1);
}

short UdpSocket::Bind(const std::string& ip, short port, int32_t maxConnectionCnt, bool tryNext, uint8_t tryStep)
{
	return m_selector->Listen(this, ip, port, maxConnectionCnt, tryNext, tryStep);
}

bool UdpSocket::SendData(const std::string& ip, uint16_t port, const std::string& data)
{
	if(m_remoteIp.compare(ip) != 0)
	{
		m_remoteIp = ip;
	}
	m_remotePort = port;
	return m_selector->SendData(this, data);
}

bool UdpSocket::CloseSock()
{
	if (m_connectStat == CSEstablished)
	{
		
#ifdef _WIN32
		shutdown(m_sock, SD_BOTH);
		closesocket(m_sock);
#else
		shutdown(m_sock, SHUT_RDWR);
		close(m_sock);
#endif
		if (m_acceptCount > 0)
		{
			m_connectStat = CSWaitClose;
		}
		else
		{
			m_connectStat = CSWaitClear;
			m_selector->PostMsg(PMSG_ACCEPT_CLOSE, this);
		}
		return true;
	}
	return false;
}

void UdpSocket::onCloseSock()
{
	if (m_pHandler)
	{
		m_pHandler->onClose(this);
	}
	m_connectStat = CSUninitialize;
	m_sock = -1;
	if(m_deleteFlag != SockDelUninitialize)
	{
		DestorySocket(this);
	}
}

void UdpSocket::onClear()
{
	m_connectStat = CSWaitClear;
	m_selector->PostMsg(PMSG_ACCEPT_CLOSE, this);
}