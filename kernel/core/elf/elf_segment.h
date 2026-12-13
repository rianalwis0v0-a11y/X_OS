#ifndef TITAN_ELF_SEGMENT_H
#define TITAN_ELF_SEGMENT_H

#include <stdint.h>

typedef struct
{
    uint64_t address;
    uint64_t size;
    uint32_t flags;
    uint32_t type;

} elf_segment_t;


#endif
