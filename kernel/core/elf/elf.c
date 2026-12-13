#include "elf.h"
#include "elf_types.h"
#include "elf_validate.h"
#include "elf_segments.h"


uint64_t elf_entry(
    void *image
)
{
    Elf64_Ehdr *hdr =
        (Elf64_Ehdr*)image;

    return hdr->entry;
}


int elf_load(
    void *image
)
{
    if(elf_validate(image))
        return -1;

    if(elf_load_segments(image))
        return -1;

    return 0;
}
