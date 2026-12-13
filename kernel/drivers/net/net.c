#include "net.h"


static titan_net_driver_t *active_driver = 0;


void net_init(void)
{
    active_driver = 0;
}


int net_register(
    titan_net_driver_t *driver
)
{
    if(!driver)
        return -1;


    active_driver = driver;


    if(driver->init)
        return driver->init();


    return 0;
}
