#include "mouse.h"


static int mouse_x = 0;
static int mouse_y = 0;
static int mouse_buttons = 0;

static unsigned char mouse_cycle = 0;
static unsigned char mouse_packet[3];


static inline unsigned char inb(unsigned short port)
{
    unsigned char value;

    __asm__ volatile(
        "inb %1, %0"
        : "=a"(value)
        : "Nd"(port)
    );

    return value;
}


static inline void outb(unsigned short port, unsigned char value)
{
    __asm__ volatile(
        "outb %0, %1"
        :
        : "a"(value), "Nd"(port)
    );
}


static void mouse_write(unsigned char data)
{
    while((inb(0x64) & 2) != 0)
    {
    }

    outb(0x64, 0xD4);

    while((inb(0x64) & 2) != 0)
    {
    }

    outb(0x60, data);
}


static unsigned char mouse_read(void)
{
    while((inb(0x64) & 1) == 0)
    {
    }

    return inb(0x60);
}


void mouse_init(void)
{
    mouse_x = 0;
    mouse_y = 0;
    mouse_buttons = 0;

    /*
       Enable auxiliary mouse device
    */

    while(inb(0x64) & 2)
    {
    }

    outb(0x64, 0xA8);


    /*
       Enable mouse interrupts
    */

    while(inb(0x64) & 2)
    {
    }

    outb(0x64, 0x20);

    unsigned char status = mouse_read();

    status |= 0x02;

    while(inb(0x64) & 2)
    {
    }

    outb(0x64, 0x60);

    mouse_write(status);


    /*
       Tell mouse to start sending data
    */

    mouse_write(0xF4);

    mouse_read();
}


void mouse_handler(void)
{
    unsigned char data = inb(0x60);

    mouse_packet[mouse_cycle] = data;

    mouse_cycle++;

    if(mouse_cycle == 3)
    {
        mouse_cycle = 0;


        mouse_buttons = mouse_packet[0] & 0x07;


        int x_move = mouse_packet[1];
        int y_move = mouse_packet[2];


        if(mouse_packet[0] & 0x10)
            x_move -= 256;


        if(mouse_packet[0] & 0x20)
            y_move -= 256;


        mouse_x += x_move;
        mouse_y -= y_move;
    }
}


int mouse_get_x(void)
{
    return mouse_x;
}


int mouse_get_y(void)
{
    return mouse_y;
}


int mouse_get_buttons(void)
{
    return mouse_buttons;
}


/*
    Titan/GNU Driver ABI
*/

int driver_init(void)
{
    mouse_init();
    return 0;
}


int driver_start(void)
{
    return 0;
}


int driver_stop(void)
{
    return 0;
}


int driver_shutdown(void)
{
    return 0;
}