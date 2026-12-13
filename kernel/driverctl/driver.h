#ifndef TITAN_DRIVER_H
#define TITAN_DRIVER_H

#include <stdint.h>


#define MAX_DRIVERS 128

#define DRIVER_MAGIC 0x54445256


typedef struct titan_driver
{
    uint32_t magic;

    const char *name;

    uint32_t version;


    int (*load)(void);

    int (*unload)(void);


    /*
        Legacy compatibility
    */

    int (*init)(void);

    int (*write)(const char *data);


} titan_driver_t;



void driver_init(void);


int driver_register(
    titan_driver_t *driver
);


titan_driver_t *driver_find(
    const char *name
);


#endif
