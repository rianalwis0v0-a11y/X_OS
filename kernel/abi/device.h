#ifndef TITAN_DEVICE_ABI_H
#define TITAN_DEVICE_ABI_H


#include <stdint.h>


#define TITAN_DEVICE_VERSION 1


typedef uint64_t titan_device_t;


typedef struct
{
    titan_device_t id;

    char name[32];

    uint64_t flags;

} titan_device_info_t;


#define DEVICE_READ   1
#define DEVICE_WRITE  2
#define DEVICE_IOCTL  4


#endif
