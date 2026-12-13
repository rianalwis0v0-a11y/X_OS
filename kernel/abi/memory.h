#ifndef TITAN_MEMORY_ABI_H
#define TITAN_MEMORY_ABI_H


#include <stdint.h>


/*
    Titan Memory ABI
*/


#define TITAN_MEMORY_VERSION 1



typedef struct
{
    uint64_t total;

    uint64_t used;

    uint64_t free;

} titan_memory_info_t;



#endif
