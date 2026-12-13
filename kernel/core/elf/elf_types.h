#ifndef TITAN_ELF_TYPES_H
#define TITAN_ELF_TYPES_H

#include <stdint.h>

#define ELF_MAGIC 0x464C457F

#define ELFCLASS64 2
#define ELFDATA2LSB 1

#define ET_EXEC 2
#define ET_DYN 3

#define EM_X86_64 62

#define PT_NULL 0
#define PT_LOAD 1
#define PT_DYNAMIC 2
#define PT_INTERP 3
#define PT_NOTE 4
#define PT_PHDR 6
#define PT_TLS 7

#define PF_X 1
#define PF_W 2
#define PF_R 4


typedef struct
{
    uint32_t magic;
    uint8_t ident[12];

    uint16_t type;
    uint16_t machine;

    uint32_t version;

    uint64_t entry;
    uint64_t phoff;
    uint64_t shoff;

    uint32_t flags;

    uint16_t ehsize;
    uint16_t phentsize;
    uint16_t phnum;

    uint16_t shentsize;
    uint16_t shnum;
    uint16_t shstrndx;

} Elf64_Ehdr;


typedef struct
{
    uint32_t type;
    uint32_t flags;

    uint64_t offset;

    uint64_t vaddr;
    uint64_t paddr;

    uint64_t filesz;
    uint64_t memsz;

    uint64_t align;

} Elf64_Phdr;


#endif
