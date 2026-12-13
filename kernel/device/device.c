#include "device.h"


static titan_device_t *devices[MAX_DEVICES];



static int device_strcmp(
    const char *a,
    const char *b
)
{
    while(*a && *b)
    {
        if(*a != *b)
            return 1;

        a++;
        b++;
    }


    return (*a != *b);
}



void device_init(void)
{
    for(int i = 0; i < MAX_DEVICES; i++)
        devices[i] = 0;
}



int device_register(
    titan_device_t *device
)
{
    if(!device)
        return -1;


    for(int i = 0; i < MAX_DEVICES; i++)
    {
        if(devices[i] == 0)
        {
            devices[i] = device;
            return 0;
        }
    }


    return -2;
}



titan_device_t *device_find(
    const char *name
)
{
    if(!name)
        return 0;


    for(int i = 0; i < MAX_DEVICES; i++)
    {
        if(devices[i] &&
           devices[i]->name)
        {
            if(device_strcmp(
                devices[i]->name,
                name
            ) == 0)
            {
                return devices[i];
            }
        }
    }


    return 0;
}



int device_write(
    const char *name,
    const char *data
)
{
    titan_device_t *dev =
        device_find(name);


    if(!dev || !dev->write)
        return -1;


    return dev->write(data);
}
