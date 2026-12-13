#ifndef TITAN_DEVICE_H
#define TITAN_DEVICE_H

#define MAX_DEVICES 64


typedef struct titan_device
{
    const char *name;

    int (*write)(const char *data);

    int (*read)(char *buffer);

} titan_device_t;


void device_init(void);


int device_register(
    titan_device_t *device
);


titan_device_t *device_find(
    const char *name
);


int device_write(
    const char *name,
    const char *data
);


#endif
