#ifndef TITAN_ELF_STACK_H
#define TITAN_ELF_STACK_H

#include <stdint.h>

uint64_t elf_build_stack(
    char** argv,
    char** envp
);

#endif
