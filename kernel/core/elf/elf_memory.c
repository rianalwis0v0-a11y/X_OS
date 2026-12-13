#include "elf_memory.h"

#include "../mm/paging.h"


void* elf_memory_map(
    uint64_t address,
    uint64_t size,
    uint32_t flags
)
{
    /*
        Map ELF segment memory.
        Connects ELF loader to Titan paging.
    */

    paging_map(
        address,
        size,
        flags
    );

    return (void*)address;
}



void elf_memory_zero(
    void* address,
    uint64_t size
)
{
    unsigned char* ptr =
        (unsigned char*)address;


    for(uint64_t i = 0; i < size; i++)
    {
        ptr[i] = 0;
    }
}
