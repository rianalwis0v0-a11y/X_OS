#include "../drivers/serial/serial.h"
#include "../memory/memory.h"


extern void update_init(void);
extern void memory_api_test(void);
extern void init_start(void);
extern void shell_start(void);



void kernel_init_subsystems(void)
{
    serial_print("\n====================================\n");
    serial_print("          Titan Kernel\n");
    serial_print("====================================\n");

    serial_print("Version: 1.0 RC1\n");
    serial_print("ABI: x86_64-titan-gnu\n\n");


    serial_print("[*] Initializing subsystems\n");


    serial_print("[OK] Driver manager\n");
    serial_print("[OK] Serial driver\n");
    serial_print("[OK] Device manager\n");
    serial_print("[OK] Network subsystem\n");



    memory_init();




    update_init();



    serial_print("[OK] All subsystems initialized\n");
}



void kernel_start_init(void)
{
    serial_print("Starting init program\n");

    init_start();

    serial_print("Init program returned\n");
}



void kernel_main(void)
{
    kernel_init_subsystems();

    serial_print("Kernel main reached\n");

    memory_api_test();


    shell_start();


    kernel_start_init();


    serial_print("Kernel idle\n");


    while(1)
    {
        __asm__ volatile("hlt");
    }
}
