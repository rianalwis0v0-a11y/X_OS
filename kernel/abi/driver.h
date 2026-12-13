#ifndef TITAN_DRIVER_ABI_H
#define TITAN_DRIVER_ABI_H

#include <stdint.h>


#define TITAN_DRIVER_MAGIC 0x54445256

#define TITAN_DRIVER_VERSION 1


typedef struct
{
    uint32_t magic;

    uint32_t version;

    uint32_t arch;

    uint32_t flags;


    uint64_t code_size;

    uint64_t data_size;


    char name[32];


} titan_driver_header_t;



typedef struct
{

    const char *name;


    int (*init)(void);


    int (*write)(
        const char *data
    );


} titan_driver_t;



#endif
