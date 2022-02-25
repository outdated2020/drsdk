#ifndef _SOCK_DEF_H_
#define _SOCK_DEF_H_
#include <stdint.h>

enum eSockType 
{
    SOCK_TYPE_UDP,
    SOCK_TYPE_TCP,
    SOCK_TYPE_UNKNOW = 9999
};

enum SelectorRes
{
    SELECTOR_SUCCESS = 0,
    SELECTOR_UNINITIALIZED_ERR = -1,
    SELECTOR_NOT_START_ERR = -2,

    SELECTOR_INIT_SOCK_LIB_ERR = -2000,
    SELECTOR_CREATE_IOCP_ERR = -2001,

    SELECTOR_UNKNOW_ERR = -9999,
};

enum SockError
{
    SOCK_UNKNOW_ERR = -1,
};

#endif