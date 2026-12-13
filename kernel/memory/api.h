#ifndef TITAN_MEMORY_API_H
#define TITAN_MEMORY_API_H

#include <stdint.h>

void* titan_alloc(uint64_t size);
void titan_release(void* ptr);

#endif
