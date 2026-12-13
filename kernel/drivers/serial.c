#include <stdint.h>

#define COM1 0x3F8

static inline void outb(uint16_t port, uint8_t value)
{
    asm volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

static inline uint8_t inb(uint16_t port)
{
    uint8_t value;
    asm volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

void serial_init()
{
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x80);
    outb(COM1 + 0, 0x03);
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x03);
}

void serial_write(char c)
{
    while (!(inb(COM1 + 5) & 0x20));

    outb(COM1, c);
}

void serial_print(const char* s)
{
    while (*s)
    {
        serial_write(*s++);
    }
}

void serial_print_hex(uint64_t value)
{
    char hex[] = "0123456789ABCDEF";
    char out[17];

    out[16] = 0;

    for(int i = 15; i >= 0; i--)
    {
        out[i] = hex[value & 0xF];
        value >>= 4;
    }

    serial_print("0x");
    serial_print(out);
}
