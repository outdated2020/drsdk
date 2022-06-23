#ifndef _SELECTOR_IOCP_DEF_H_
#define _SELECTOR_IOCP_DEF_H_

#include <atomic>
#include <list>

#include "PerIoContext.h"
#include "AutoBuffer.h"
#include "SelectorBase.h"

#define MAX_FREE_SERVER_CTX 1000
#define MAX_FREE_CLIENT_CTX 1000
#define MAX_TRY_LISTEN_NUM 100
#define MAX_POST_ACCEPT 10
#define EXIT_SIGNAL NULL

struct SockKeepAliveParam
{
	bool keepalive;
	int time;
	int interval;

	SockKeepAliveParam()
		: keepalive(true)
		, time(DEFAULT_TIMEOUT)
		, interval(DEFAULT_TIMEOUT_INTEVAL)
	{

	}
};

struct SockContext
{
	SockIoType						sockIoType;
	SOCKADDR_IN						remoteAddr;
	SOCKADDR_IN						localAddr;
	RecvIoContext*					recvIoCtx;
	ConnectIoContext*				connectIoCtx;
	IoContext*						sendIoCtx;
	AutoBuffer						inBuf;
	AutoBuffer						outBuf;
	std::vector<AcceptIoContext*>	acceptIoCtxList;
	std::queue<AutoBuffer>			outBufQue;
	std::mutex						bufLock;

	SockContext(SockIoType sockIoType = SockIoTypeUnknow, const SOCKET &socket = INVALID_SOCKET)
		: sockIoType(sockIoType)
		, recvIoCtx(new RecvIoContext())
		, connectIoCtx(new ConnectIoContext())
		, sendIoCtx(new IoContext(ePostType::SEND))
	{
		Reset();
	}

	~SockContext()
	{
		if(recvIoCtx)
		{
			delete recvIoCtx;
			recvIoCtx = nullptr;
		}
		if(sendIoCtx)
		{
			delete sendIoCtx;
			recvIoCtx = nullptr;
		}
		if(connectIoCtx)
		{
			delete connectIoCtx;
			connectIoCtx = nullptr;
		}
	}

	void Reset()
	{
		memset(&remoteAddr, 0, sizeof(remoteAddr));
		memset(&localAddr, 0, sizeof(localAddr));
		std::unique_lock<std::mutex> lock(bufLock);
		while(!outBufQue.empty())
		{
			outBufQue.pop();
		}
	}
};


#endif