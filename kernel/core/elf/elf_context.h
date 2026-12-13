#ifndef TITAN_ELF_CONTEXT_H
#define TITAN_ELF_CONTEXT_H

#include <stdint.h>

typedef struct
{
    uint64_t entry;
    uint64_t segment_count;
    uint64_t process_id;

} elf_context_t;


#endif
