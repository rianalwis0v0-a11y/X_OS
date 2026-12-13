#include "api.h"
#include "memory.h"

void* titan_alloc(uint64_t size)
{
    return kmalloc(size);
}


void titan_release(void* ptr)
{
    kfree(ptr);
}
