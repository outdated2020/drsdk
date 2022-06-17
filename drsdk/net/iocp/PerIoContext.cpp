#ifdef _WIN32
#include "PerIoContext.h"

IoContext::IoContext(ePostType type) 
	: postType(type)
	, refCnt(0)
{
	memset(&overlapped, 0, sizeof(OVERLAPPED));
}

IoContext::~IoContext()
{
	
}

void IoContext::ResetBuffer()
{
	memset(&overlapped, 0, sizeof(OVERLAPPED));
}

IoContext* IoContext::AddIoRef()
{
	refCnt++;
	return this;
}

void IoContext::UnRefIo()
{
	refCnt--;
}

int IoContext::GetRefCnt()
{
	return refCnt;
}

AcceptIoContext::AcceptIoContext(SOCKET acceptSocket)
	: IoContext(ePostType::ACCEPT)
	, acceptSock(acceptSocket)
	, keepalive(true)
	, time(30)
	, interval(1)
{
	memset(acceptBuf, 0, MAX_BUFFER_LEN);
	wsaBuf.buf = (PCHAR)acceptBuf;
	wsaBuf.len = MAX_BUFFER_LEN;
}

AcceptIoContext::~AcceptIoContext()
{
}

void AcceptIoContext::ResetBuffer()
{
	memset(&overlapped, 0, sizeof(OVERLAPPED));
	memset(&acceptBuf, 0, MAX_BUFFER_LEN);
}

RecvIoContext::RecvIoContext()
	: IoContext(ePostType::RECV)
	, firstPostRecv(true)
{
	memset(&recvBuf, 0, MAX_BUFFER_LEN);
	wsaBuf.buf = (PCHAR)recvBuf;
	wsaBuf.len = MAX_BUFFER_LEN;
}

RecvIoContext::~RecvIoContext()
{
}

void RecvIoContext::ResetBuffer()
{
	memset(&overlapped, 0, sizeof(OVERLAPPED));
	memset(&recvBuf, 0, MAX_BUFFER_LEN);
}

ConnectIoContext::ConnectIoContext(SOCKET connectSock)
	: connectSock(connectSock)
	, IoContext(ePostType::CONNECT)
{
	memset(&recvBuf, 0, MAX_BUFFER_LEN);
	wsaBuf.buf = (PCHAR)recvBuf;
	wsaBuf.len = MAX_BUFFER_LEN;
}

ConnectIoContext::~ConnectIoContext()
{
}

void ConnectIoContext::ResetBuffer()
{
	memset(&overlapped, 0, sizeof(OVERLAPPED));
	memset(&recvBuf, 0, MAX_BUFFER_LEN);
}

#endif