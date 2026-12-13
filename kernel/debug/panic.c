#include "panic.h"


void titan_panic(const char *msg)
{
    volatile unsigned short *vga =
        (volatile unsigned short*)0xB8000;


    int i=0;

    while(msg[i])
    {
        vga[i] = msg[i] | 0x0400;
        i++;
    }


    while(1)
    {
        asm volatile("hlt");
    }
}
