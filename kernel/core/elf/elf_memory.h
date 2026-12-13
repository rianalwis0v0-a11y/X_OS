#ifndef TITAN_ELF_MEMORY_H
#define TITAN_ELF_MEMORY_H

#include <stdint.h>

void* elf_memory_map(
    uint64_t address,
    uint64_t size,
    uint32_t flags
);

void elf_memory_zero(
    void* address,
    uint64_t size
);

#endif
