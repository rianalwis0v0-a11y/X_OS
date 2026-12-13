#include "../../abi/tabi.h"
#include <stdint.h>

void terminal_write(
    const char *text
)
{
    volatile uint16_t *vga =
        (volatile uint16_t*)0xB8000;


    static uint64_t cursor = 0;


    while(*text)
    {
        vga[cursor++] =
            ((uint16_t)*text++) | 0x0700;
    }
}
