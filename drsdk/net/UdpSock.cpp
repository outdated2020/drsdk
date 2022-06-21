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
}

short UdpSocket::Listen(const std::string& ip, short port, bool tryNext)
{
	return Listen(ip, port, DEFAULT_MAX_CONNECTION_CNT, tryNext, 1);
}

short UdpSocket::Listen(const std::string& ip, short port, int32_t maxConnectionCnt, bool tryNext, uint8_t tryStep)
{
	return m_selector->Listen(this, ip, port, maxConnectionCnt, tryNext, tryStep);
}

int32_t UdpSocket::Connect(const std::string& ip, short port, bool async)
{
	return m_selector->Connect(this, ip, port, async);
}

bool UdpSocket::SendData(const std::string& ip, uint16_t port, const std::string& data)
{
	if(m_remoteIp.compare(ip) != 0 || m_remotePort != port)
	{
		m_remoteIp = ip;

	}
			m_remotePort = port;
	return m_selector->SendData(this, data);
}

SockBase* UdpSocket::onConnect(uint64_t sock, bool accept)
{
	UdpSocket* tcpSock = nullptr;
	if(accept)
	{
		tcpSock = AllocSocket();
		tcpSock->m_deleteFlag = SockDelNomal;
		tcpSock->m_sock = sock;
	}
	return tcpSock;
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