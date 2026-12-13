
#include <stdint.h>


#define ELF_USER_READ  4
#define ELF_USER_WRITE 2
#define ELF_USER_EXEC  1


uint64_t elf_translate_permissions(
    uint32_t flags
)
{

    uint64_t result=0;


    if(flags & 4)
        result |= ELF_USER_READ;


    if(flags & 2)
        result |= ELF_USER_WRITE;


    if(flags & 1)
        result |= ELF_USER_EXEC;


    return result;

}

