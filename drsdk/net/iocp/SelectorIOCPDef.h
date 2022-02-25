#ifndef _SELECTOR_IOCP_DEF_H_
#define _SELECTOR_IOCP_DEF_H_

#include <atomic>

#include "PerIoContext.h"
#include "AutoBuffer.h"

#define MAX_FREE_SERVER_CTX 1000
#define MAX_FREE_CLIENT_CTX 1000
#define MAX_TRY_LISTEN_NUM 100
#define MAX_POST_ACCEPT 100
#define EXIT_SIGNAL NULL
#define DEFAULT_MAX_CONNECTION_CNT 10000
#define DEFAULT_TIMEOUT	30
#define DEFAULT_TIMEOUT_INTEVAL 1

#define IO_HANDLE void*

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

enum SockType
{
	SockTypeUnknow = -1,
	SockTypeAccept = 0,
	SockTypeConnect = 1,
};

struct SockContext
{
	SockType					sockType;
	SOCKET						sock;
	SOCKADDR_IN					remoteAddr;
	SOCKADDR_IN					localAddr;
	std::atomic<uint64_t>		ioCtxCount;
	RecvIoContext*				recvIoCtx;
	ConnectIoContext*			connectIoCtx;
	IoContext*					sendIoCtx;
	AutoBuffer					inBuf;
	AutoBuffer					outBuf;
	std::queue<AutoBuffer>		outBufQue;
	std::mutex					bufLock;

	SockContext(SockType sockType = SockTypeUnknow, const SOCKET &socket = INVALID_SOCKET)
		: sockType(sockType)
		, sock(socket)
		, ioCtxCount(0)
		, recvIoCtx(new RecvIoContext())
		, connectIoCtx(new ConnectIoContext())
		, sendIoCtx(new IoContext(ePostType::SEND))
	{
		memset(&remoteAddr, 0, sizeof(remoteAddr));
		memset(&localAddr, 0, sizeof(localAddr));
	}

	~SockContext()
	{
		delete recvIoCtx;
		recvIoCtx = nullptr;
		delete sendIoCtx;
		recvIoCtx = nullptr;
		delete connectIoCtx;
		connectIoCtx = nullptr;
	}

	void Reset()
	{
		ioCtxCount = 0;
		memset(&remoteAddr, 0, sizeof(remoteAddr));
		memset(&localAddr, 0, sizeof(localAddr));
	}
};

#endif