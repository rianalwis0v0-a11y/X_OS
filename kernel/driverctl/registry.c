#include "driver.h"
#include <string.h>


extern titan_driver_t *driver_find(
    const char *name
);


titan_driver_t *driver_get(
    const char *name
)
{
    return driver_find(name);
}
