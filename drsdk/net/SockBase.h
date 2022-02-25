#ifndef _SOCK_BASE_H_
#define _SOCK_BASE_H_
#include <string>
#include "SockDef.h"

class SockHandler;

    uint32_t     m_ip;
    uint32_t     m_timeout;
    int32_t      m_sock;
    uint16_t     m_port;
    bool         m_enable;
    eSockType    m_sockType;
    
    SockHandler* m_pHandler;
class SockBase
{
public:
    SockBase():m_ip(0),m_timeout(0),m_sock(-1),m_port(0),m_enable(true),m_sockType(SOCK_TYPE_UNKNOW),m_pHandler(NULL){};
    SockBase(eSockType type):m_ip(0),m_timeout(0),m_sock(-1),m_port(0),m_enable(true),m_sockType(type),m_pHandler(NULL){};
	virtual ~SockBase() {};
public:
    virtual void CloseTimeout(uint32_t tNow) = 0;
    virtual int  onReadSock() = 0;
    virtual int  onWriteSock() = 0;
    virtual void onError() = 0;
    virtual void onCloseScok() = 0;
    virtual int  SendBin(uint32_t ip, uint16_t port, const std::string& data) = 0;

    virtual void SetTimeout(uint32_t ms) { m_timeout = ms; };
public:
    uint32_t     m_ip;
    uint32_t     m_timeout;
    int32_t      m_sock;
    uint16_t     m_port;
    bool         m_enable;
    eSockType    m_sockType;
    
    SockHandler* m_pHandler;
};

class SockHandler
{
public:
    virtual int SockRead(SockBase*) = 0;
    virtual int SockWrite(SockBase*) = 0;
    virtual void onConnect(SockBase*) = 0;
    virtual int onDataRecv(const char*, int, SockBase*) = 0;
    virtual int onClose(SockBase*) = 0;
};
#endif