#include "../../tglibc/titan-lite-libc/titan-driver.h"

static const titan_driver_api_t *titan_api;

int driver_init(const titan_driver_api_t *api)
{
    titan_api = api;

    if (!titan_api)
        return -1;

    if (titan_api->register_device("keyboard") != 0)
        return -1;

    if (titan_api->log)
        titan_api->log("Titan keyboard driver initialized");

    return 0;
}
