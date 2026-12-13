#include "keyboard.h"

static char key_buffer = 0;

static inline unsigned char inb(unsigned short port)
{
    unsigned char value;
    __asm__ __volatile__("inb %1, %0"
                         : "=a"(value)
                         : "Nd"(port));
    return value;
}

void keyboard_init(void)
{
    key_buffer = 0;
}

void keyboard_handler(void)
{
    unsigned char scancode = inb(0x60);

    switch(scancode)
    {
        case 0x1E: key_buffer = 'a'; break;
        case 0x30: key_buffer = 'b'; break;
        case 0x2E: key_buffer = 'c'; break;
        case 0x20: key_buffer = 'd'; break;
        case 0x12: key_buffer = 'e'; break;
        case 0x21: key_buffer = 'f'; break;

        default:
            break;
    }
}

char keyboard_getchar(void)
{
    char c = key_buffer;
    key_buffer = 0;
    return c;
}