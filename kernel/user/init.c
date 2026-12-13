#include "init.h"
extern void serial_print(const char *s);

/*
    Titan init program loader placeholder.

    This is the first user-space bootstrap stage.
    Later this will contain:
    - ELF/XEX loading
    - process creation
    - user mode transition
*/

uint8_t init_program[] =
{
    0x00
};

uint64_t init_program_size = sizeof(init_program);


void init_start(void)
{
    serial_print("[INIT] Titan init system starting\n");

    serial_print("[INIT] Embedded init image loaded\n");

    serial_print("[INIT] Image size: 1 byte\n");

    serial_print("[INIT] No user program attached yet\n");

    serial_print("[INIT] Init system ready\n");
}
