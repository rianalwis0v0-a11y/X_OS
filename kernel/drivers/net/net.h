#ifndef TITAN_NET_H
#define TITAN_NET_H

#include <stdint.h>


typedef struct
{
    const char *name;

    int (*init)(void);

    int (*send)(
        uint8_t *data,
        uint64_t size
    );

    int (*receive)(
        uint8_t *buffer,
        uint64_t size
    );

} titan_net_driver_t;



void net_init(void);


int net_register(
    titan_net_driver_t *driver
);


#endif
