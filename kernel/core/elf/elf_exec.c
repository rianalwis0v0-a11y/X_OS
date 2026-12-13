#include "elf_exec.h"
#include "elf.h"

#include "../process/process.h"


int elf_execute(
    void *image
)
{
    if(elf_load(image))
        return -1;


    uint64_t entry =
        elf_entry(image);


    if(entry == 0)
        return -1;


    titan_process_t *process =
        process_create(entry);


    if(!process)
        return -1;


    process->state =
        PROCESS_READY;


    return 0;
}
