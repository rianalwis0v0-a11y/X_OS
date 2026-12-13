#include <string.h>
#include "loader.h"

#include "driver.h"



extern titan_driver_t serial_driver;



int driver_load(
    const char *name
)
{
    if(!name)
        return -1;


    if(strcmp(name, "serial") == 0)
    {
        return driver_register(
            &serial_driver
        );
    }


    return -1;
}
