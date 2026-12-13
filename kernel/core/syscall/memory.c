#include "../../abi/tabi.h"
#include "../../abi/syscalls.h"
#include "../../memory/memory.h"


void* sys_xalloc(long size)
{
    return memory_alloc((uint64_t)size);
}


void sys_xfree(long address)
{
    memory_free((void*)address);
}
