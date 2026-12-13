#ifndef TITAN_IPC_ABI_H
#define TITAN_IPC_ABI_H


#include <stdint.h>


#define TITAN_IPC_VERSION 1


typedef uint64_t titan_channel_t;


typedef struct
{
    uint64_t size;

    uint8_t data[256];

} titan_message_t;


#endif
