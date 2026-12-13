#include "elf_segments.h"
#include "elf_memory.h"

#include <stdint.h>


/*
    Load ELF PT_LOAD segments

    Current:
    - validate segment type
    - request memory region
    - copy file data
    - clear BSS

    Future:
    - page mapping
    - permissions
    - copy-on-write
*/


int elf_load_segments(void* image)
{

    Elf64_Ehdr* hdr =
        (Elf64_Ehdr*)image;



    Elf64_Phdr* phdr =
        (Elf64_Phdr*)
        ((uint8_t*)image + hdr->phoff);



    for(int i = 0;
        i < hdr->phnum;
        i++)
    {

        /*
            Ignore non-loadable segments
        */

        if(phdr[i].type != PT_LOAD)
            continue;



        /*
            Map memory for segment
        */

        uint8_t* destination =
            (uint8_t*)
            elf_memory_map(
                phdr[i].vaddr,
                phdr[i].memsz,
                phdr[i].flags
            );


        if(destination == 0)
            return -1;



        /*
            Source data inside ELF file
        */

        uint8_t* source =
            (uint8_t*)image +
            phdr[i].offset;



        /*
            Copy initialized data
            (.text .data)
        */

        for(uint64_t j = 0;
            j < phdr[i].filesz;
            j++)
        {
            destination[j] =
                source[j];
        }



        /*
            Clear uninitialized data
            (.bss)
        */

        if(phdr[i].memsz >
           phdr[i].filesz)
        {

            elf_memory_zero(
                destination + phdr[i].filesz,
                phdr[i].memsz -
                phdr[i].filesz
            );

        }

    }


    return 0;
}
