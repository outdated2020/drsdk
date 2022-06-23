#include "TcpSock.h"

#ifdef _WIN32
#include "iocp/SelectorIOCP.h"
#else
#endif

TcpSocket::TcpSocket()
	: SockBase(SOCK_TYPE_TCP)
	, m_selector(nullptr)
{
#ifdef _WIN32
	m_selector = SelectorIOCP::GetInstance();
#else

#endif
	m_selector->Init();
	m_selector->Start();
}

TcpSocket::~TcpSocket()
{
	CloseSock();
}

void TcpSocket::SetKeepAlive(bool keepalive, int time, int interval)
{
	return m_selector->SetKeepAlive(keepalive, time, interval);
}

short TcpSocket::Listen(const std::string& ip, short port, bool tryNext)
{
	return Listen(ip, port, DEFAULT_MAX_CONNECTION_CNT, tryNext, 1);
}

short TcpSocket::Listen(const std::string& ip, short port, int32_t maxConnectionCnt, bool tryNext, uint8_t tryStep)
{
	return m_selector->Listen(this, ip, port, maxConnectionCnt, tryNext, tryStep);
}

int32_t TcpSocket::Connect(const std::string& ip, short port, bool async)
{
	return m_selector->Connect(this, ip, port, async);
}

bool TcpSocket::SendData(const std::string& data)
{
	return m_selector->SendData(this, data);
}

SockBase* TcpSocket::onConnect(uint64_t sock, bool accept)
{
	TcpSocket* tcpSock = nullptr;
	if(accept)
	{
		tcpSock = AllocSocket();
		tcpSock->m_deleteFlag = SockDelNomal;
		tcpSock->m_sock = sock;
	}
	return tcpSock;
}

bool TcpSocket::CloseSock()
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

void TcpSocket::onCloseSock()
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

void TcpSocket::onClear()
{
	m_connectStat = CSWaitClear;
	m_selector->PostMsg(PMSG_ACCEPT_CLOSE, this);
}