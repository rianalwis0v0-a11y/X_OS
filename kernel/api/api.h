#ifndef TITAN_API_H
#define TITAN_API_H

#include <stdint.h>

#define TITAN_API_VERSION 1


typedef struct
{
    uint64_t version;

    void* (*alloc)(uint64_t size);
    void (*free)(void* ptr);

} titan_api_table_t;


extern titan_api_table_t titan_api;


#endif
