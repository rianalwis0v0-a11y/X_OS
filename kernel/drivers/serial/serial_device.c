#include "serial.h"


static int serial_device_write(
    const char *data
)
{
    return serial_driver.write(data);
}



titan_device_t serial_console =
{
    .name = "console",

    .write = serial_device_write,

    .read = 0
};
