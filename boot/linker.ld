ENTRY(_start)

SECTIONS
{
    . = 1M;


    .multiboot :
    {
        KEEP(*(.multiboot))
    }


    .text :
    {
        *(.text*)
    }


    .rodata :
    {
        *(.rodata*)
    }


    .data :
    {
        *(.data*)
    }


    .bss :
    {
        __bss_start = .;

        *(COMMON)
        *(.bss*)
        
        . = ALIGN(4096);

        __bss_end = .;
    }
}
