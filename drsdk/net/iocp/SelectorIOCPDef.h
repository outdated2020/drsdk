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

#define LINFO  0
#define LDEBUG 1
#define LERROR 2
#define LWARN  3

#include <sstream>
#define LOG(level, msg) {\
	LOG_##level(msg)\
}\

#define LOG_LINFO(msg) { \
	std::stringstream ss; \
	ss << msg; \
	std::cout << "[Info] " << ss.str() << std::endl;\
}\

#define LOG_LDEBUG(msg) { \
	std::stringstream ss; \
	ss << msg; \
	std::cout << "[Debug] " << ss.str() << std::endl;\
}\

#define LOG_LERROR(msg) { \
	std::stringstream ss; \
	ss << msg; \
	std::cout << "[Error] " << ss.str() << std::endl;\
}\

#define LOG_LWARN(msg) { \
	std::stringstream ss; \
	ss << msg; \
	std::cout << "[Warning] " << ss.str() << std::endl;\
}\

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
	//SOCKET							sock;
	SOCKADDR_IN						remoteAddr;
	SOCKADDR_IN						localAddr;
	//std::atomic<uint64_t>			ioCtxCount;
	RecvIoContext*					recvIoCtx;
	ConnectIoContext*				connectIoCtx;
	IoContext*						sendIoCtx;
	SockBase*						pUser;
	AutoBuffer						inBuf;
	AutoBuffer						outBuf;
    std::vector<AcceptIoContext*>	acceptIoCtxList;
	//std::set<SockContext*>		sockCtxSet;
	//std::list<SockContext*>		freeSockCtxList;
	//std::mutex					sockCtxLock;
	std::queue<AutoBuffer>			outBufQue;
	std::mutex						bufLock;

	SockContext(SockIoType sockIoType = SockIoTypeUnknow, const SOCKET &socket = INVALID_SOCKET)
		: sockIoType(sockIoType)
		//, sock(socket)
		//, ioCtxCount(0)
		, recvIoCtx(new RecvIoContext())
		, connectIoCtx(new ConnectIoContext())
		, sendIoCtx(new IoContext(ePostType::SEND))
		, pUser(nullptr)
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
		//ClearSockCtx();
	}

	void Reset()
	{
		pUser = nullptr;
		//ioCtxCount = 0;
		memset(&remoteAddr, 0, sizeof(remoteAddr));
		memset(&localAddr, 0, sizeof(localAddr));
		std::unique_lock<std::mutex> lock(bufLock);
		while(!outBufQue.empty())
		{
			outBufQue.pop();
		}
	}

	//void addsockctx(sockcontext* psockctx)
	//{
	//	std::lock_guard<std::mutex> lock(sockctxlock);
	//	auto iter = sockctxset.find(psockctx);
	//	if(iter == sockctxset.end())
	//	{
	//		sockctxset.insert(psockctx);
	//	}
	//}

	//sockcontext* findsockctx(sockcontext* psockctx)
	//{
	//	std::lock_guard<std::mutex> lock(sockctxlock);
	//	auto iter = sockctxset.find(psockctx);
	//	if(iter != sockctxset.end())
	//	{
	//		return *iter;
	//	}
	//}

	//void removesockctx(sockcontext* psockctx)
	//{
	//	std::lock_guard<std::mutex> lock(sockctxlock);
	//	auto iter = sockctxset.find(psockctx);
	//	if(iter != sockctxset.end())
	//	{
	//		iter = sockctxset.erase(iter);

	//		psockctx->ioctxcount = 0;
	//		freesockctxlist.emplace_back(psockctx);
	//	}
	//}

	//void clearsockctx()
	//{
	//	std::unique_lock<std::mutex> lock(sockctxlock);
	//	auto sockiter = sockctxset.begin();
	//	while(sockiter != sockctxset.end())
	//	{
	//		delete *sockiter;
	//		sockiter = sockctxset.erase(sockiter);
	//	}
	//	auto freesockiter = freesockctxlist.begin();
	//	while(freesockiter != freesockctxlist.end())
	//	{
	//		delete *freesockiter;
	//		freesockiter = freesockctxlist.erase(freesockiter);
	//	}
	//}

	//sockcontext* allocsockctx(socket sock)
	//{
	//	std::unique_lock<std::mutex> lock(sockctxlock);
	//	sockcontext* psockctx = nullptr;
	//	if (freesockctxlist.empty())
	//	{
	//		psockctx = new sockcontext(sockiotype::sockiotypeaccept, sock);
	//	}
	//	else
	//	{
	//		//定时清理?
	//		while (freesockctxlist.size() > max_free_client_ctx)
	//		{
	//			auto freeclientiter = freesockctxlist.begin();
	//			delete *freeclientiter;
	//			*freeclientiter = nullptr;
	//			freeclientiter = freesockctxlist.erase(freeclientiter);
	//		}
	//		psockctx = freesockctxlist.front();
	//		freesockctxlist.pop_front();
	//		psockctx->ioctxcount = 0;
	//		if (invalid_socket != psockctx->sock)
	//		{
	//			closesocket(psockctx->sock);
	//			psockctx->sock = invalid_socket;
	//		}
	//		psockctx->sock = sock;
	//		psockctx->reset();
	//	}
	//	return psockctx;
	//}
	//void releasesockcontext(sockcontext* psockctx)
	//{
	//	psockctx->ioctxcount--;
	//	if (psockctx->ioctxcount <= 0)
	//	{
	//		push_back to freegroup
	//		removesockctx(psockctx);
	//	}
	//}
};


#endif