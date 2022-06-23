#ifndef _PER_IO_CONTEXT_H_
#define _PER_IO_CONTEXT_H_
#ifdef _WIN32
#include <WinSock2.h>
#include <atomic>

#define MAX_BUFFER_LEN (2 << 12)

enum ePostType
{
	UNKNOWN,
	ACCEPT,
	SEND,
	RECV,
	CONNECT
};

enum ePostRes
{
	PostResSuccssed,
	PostResFailed,
	PostResInvalidSocket
};

class IoContext
{
public:
	IoContext(ePostType type);
	virtual ~IoContext();
	virtual void ResetBuffer();
public:
	OVERLAPPED			overlapped;
	ePostType			postType;
	WSABUF				wsaBuf;
};

struct AcceptIoContext : public IoContext
{
	SOCKET	acceptSock;
	bool	keepalive;
	int		time;
	int		interval;
	BYTE	acceptBuf[MAX_BUFFER_LEN];

	AcceptIoContext(SOCKET acceptSock = INVALID_SOCKET);
	~AcceptIoContext();
	void ResetBuffer();
};

struct RecvIoContext : public IoContext
{
	bool   firstPostRecv;
	BYTE recvBuf[MAX_BUFFER_LEN];

	RecvIoContext();
	~RecvIoContext();
	void ResetBuffer();
};

struct ConnectIoContext : public IoContext
{
	SOCKET connectSock;
	BYTE recvBuf[MAX_BUFFER_LEN];
	
	ConnectIoContext(SOCKET connectSock = INVALID_SOCKET);
	~ConnectIoContext();
	void ResetBuffer();
};

#endif

#endif
