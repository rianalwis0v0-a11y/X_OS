#include "../memory/api.h"
#include "../drivers/serial/serial.h"

void memory_api_test(void)
{
    serial_print("[MEM TEST] Requesting 4096 bytes\n");

    void *ptr = titan_alloc(4096);

    if(ptr)
    {
        serial_print("[MEM TEST] Allocation OK\n");
    }
    else
    {
        serial_print("[MEM TEST] Allocation FAILED\n");
        return;
    }


    serial_print("[MEM TEST] Releasing memory\n");

    titan_release(ptr);

    serial_print("[MEM TEST] Free OK\n");
}
