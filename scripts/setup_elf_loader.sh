#!/bin/bash

DIR="kernel/core/elf"

mkdir -p "$DIR"

echo "Creating modular ELF loader..."

cat > "$DIR/elf_types.h" <<'EOF'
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
EOF


cat > "$DIR/elf_validate.h" <<'EOF'
#ifndef TITAN_ELF_VALIDATE_H
#define TITAN_ELF_VALIDATE_H

int elf_validate(void* image);

#endif
EOF


cat > "$DIR/elf_validate.c" <<'EOF'
#include "elf_validate.h"
#include "elf_types.h"


int elf_validate(void* image)
{
    Elf64_Ehdr* hdr =
        (Elf64_Ehdr*)image;


    if(hdr->magic != ELF_MAGIC)
        return -1;


    if(hdr->ident[4] != ELFCLASS64)
        return -1;


    if(hdr->ident[5] != ELFDATA2LSB)
        return -1;


    if(hdr->machine != EM_X86_64)
        return -1;


    if(hdr->version != 1)
        return -1;


    if(hdr->type != ET_EXEC &&
       hdr->type != ET_DYN)
        return -1;


    return 0;
}
EOF


cat > "$DIR/elf.h" <<'EOF'
#ifndef TITAN_ELF_H
#define TITAN_ELF_H

#include <stdint.h>

int elf_load(void* image);

uint64_t elf_entry(void* image);

#endif
EOF


cat > "$DIR/elf.c" <<'EOF'
#include "elf.h"
#include "elf_types.h"
#include "elf_validate.h"

#include <stdint.h>


uint64_t elf_entry(void* image)
{
    Elf64_Ehdr* hdr =
        (Elf64_Ehdr*)image;

    return hdr->entry;
}



int elf_load(void* image)
{

    Elf64_Ehdr* hdr =
        (Elf64_Ehdr*)image;


    if(elf_validate(image))
        return -1;



    Elf64_Phdr* phdr =
        (Elf64_Phdr*)
        ((uint8_t*)image + hdr->phoff);



    for(int i = 0; i < hdr->phnum; i++)
    {

        if(phdr[i].type != PT_LOAD)
            continue;


        uint8_t* src =
            (uint8_t*)image +
            phdr[i].offset;


        uint8_t* dst =
            (uint8_t*)phdr[i].vaddr;



        for(uint64_t j=0;
            j < phdr[i].filesz;
            j++)
        {
            dst[j]=src[j];
        }


        for(uint64_t j=phdr[i].filesz;
            j < phdr[i].memsz;
            j++)
        {
            dst[j]=0;
        }

    }


    return 0;
}
EOF


touch "$DIR/elf_segments.c"
touch "$DIR/elf_segments.h"
touch "$DIR/elf_memory.c"
touch "$DIR/elf_memory.h"
touch "$DIR/elf_exec.c"
touch "$DIR/elf_exec.h"


echo "ELF loader structure created!"
