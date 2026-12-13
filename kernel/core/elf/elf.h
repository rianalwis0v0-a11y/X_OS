#ifndef TITAN_ELF_H
#define TITAN_ELF_H

#include <stdint.h>

int elf_load(void* image);

uint64_t elf_entry(void* image);

#endif


int elf_execute(void* image);



uint64_t elf_build_stack(
    char** argv,
    char** envp
);


int elf_check(uint8_t *program);



