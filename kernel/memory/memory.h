#ifndef TITAN_MEMORY_H
#define TITAN_MEMORY_H

#include <stdint.h>

void memory_init(void);

void* kmalloc(uint64_t size);
void kfree(void *ptr);

void* memory_alloc(uint64_t size);
void memory_free(void *ptr);

#endif
