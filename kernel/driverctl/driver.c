#include "driver.h"

#include <string.h>


#define MAX_DRIVERS 128


static titan_driver_t *drivers[MAX_DRIVERS];


void driver_init(void)
{
    for(int i = 0; i < MAX_DRIVERS; i++)
        drivers[i] = 0;
}



int driver_register(
    titan_driver_t *driver
)
{
    if(!driver)
        return -1;


    for(int i = 0; i < MAX_DRIVERS; i++)
    {
        if(drivers[i] == 0)
        {
            drivers[i] = driver;


            if(driver->init)
                driver->init();


            return 0;
        }
    }


    return -1;
}



titan_driver_t *driver_find(
    const char *name
)
{
    if(!name)
        return 0;


    for(int i = 0; i < MAX_DRIVERS; i++)
    {
        if(drivers[i] &&
           drivers[i]->name &&
           strcmp(
              drivers[i]->name,
              name
           ) == 0)
        {
            return drivers[i];
        }
    }


    return 0;
}
