#ifndef TITAN_SERIAL_H
#define TITAN_SERIAL_H

#include "../../driverctl/driver.h"
#include "../../device/device.h"


void serial_driver_init(void);


void serial_print(
    const char *msg
);


extern titan_driver_t serial_driver;


extern titan_device_t serial_console;


#endif

void serial_print_hex(uint64_t value);

void serial_print_hex(uint64_t value);

