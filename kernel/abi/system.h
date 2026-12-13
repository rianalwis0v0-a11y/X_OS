#ifndef TITAN_SYSTEM_ABI_H
#define TITAN_SYSTEM_ABI_H

#include <stdint.h>

#define TITAN_SYSTEM_VERSION 1


typedef struct
{
    uint64_t abi_version;
    uint64_t kernel_version;
    uint64_t memory;
} titan_system_info_t;


#endif
