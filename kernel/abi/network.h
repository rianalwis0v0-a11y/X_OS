#ifndef TITAN_NETWORK_ABI_H
#define TITAN_NETWORK_ABI_H


#include <stdint.h>


#define TITAN_NETWORK_VERSION 1


typedef uint64_t titan_socket_t;


typedef struct
{
    uint32_t address;

    uint16_t port;

} titan_sockaddr_t;


#define SOCKET_TCP 1
#define SOCKET_UDP 2


#endif
