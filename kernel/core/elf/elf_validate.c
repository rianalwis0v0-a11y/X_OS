#include "elf_validate.h"
#include "elf_types.h"

int elf_validate(void *image)
{
    if(!image)
        return -1;

    Elf64_Ehdr *hdr =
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

int elf_check(void *image)
{
    return elf_validate(image);
}
