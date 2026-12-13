#include "serial.h"


volatile unsigned short *vga =
    (volatile unsigned short*)0xB8000;


static int cursor = 0;



static int serial_load(void)
{
    cursor = 0;

    return 0;
}



static int serial_unload(void)
{
    return 0;
}



static int serial_write(
    const char *data
)
{
    int i = 0;


    while(data[i])
    {
        vga[cursor++] =
            data[i++] | 0x0700;
    }


    return i;
}



titan_driver_t serial_driver =
{
    .magic = DRIVER_MAGIC,

    .name = "serial",

    .version = 1,


    .load = serial_load,

    .unload = serial_unload,


    /*
       Legacy compatibility
    */

    .init = serial_load,

    .write = serial_write
};



void serial_driver_init(void)
{
    /*
        Deprecated.
        Driver manager loads this now.
    */
}
