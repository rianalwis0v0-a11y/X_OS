#include "linux/syscall.h"

#include "../../../memory/memory.h"


/*
    Titan Linux memory compatibility layer

    Maps Linux memory calls into Titan allocator.
    Full virtual memory mapping will replace this later.
*/


static void *linux_heap_end = 0;



long linux_sys_brk(long address)
{
    if(address == 0)
        return (long)linux_heap_end;


    linux_heap_end =
        kmalloc(
            (uint64_t)address
        );


    if(!linux_heap_end)
        return -1;


    return (long)linux_heap_end;
}



long linux_sys_mmap(
    long addr,
    long length,
    long prot,
    long flags,
    long fd,
    long offset
)
{
    (void)addr;
    (void)prot;
    (void)flags;
    (void)fd;
    (void)offset;


    void *memory =
        kmalloc(
            (uint64_t)length
        );


    if(!memory)
        return -1;


    return (long)memory;
}



long linux_sys_munmap(
    long addr,
    long length
)
{
    (void)length;


    kfree(
        (void*)addr
    );


    return 0;
}
