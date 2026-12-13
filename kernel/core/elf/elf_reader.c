#include "elf_reader.h"
#include "elf_validate.h"


int elf_read_header(
    void *image
)
{
    return elf_validate(image);
}
