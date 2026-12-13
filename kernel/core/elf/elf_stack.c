#include "elf_stack.h"


extern void*
memory_alloc(
    unsigned long size
);



uint64_t elf_build_stack(
    char** argv,
    char** envp
)
{

    uint8_t* stack =
        memory_alloc(8192);



    /*
       Future layout:

       argc
       argv[]
       envp[]
       strings

    */


    return
        (uint64_t)
        stack + 8192;

}
