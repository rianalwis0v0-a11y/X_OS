#ifndef TITAN_PAGING_H
#define TITAN_PAGING_H

#include <stdint.h>

void paging_init();

uint64_t paging_create_user_space();

void paging_map(
    uint64_t virt,
    uint64_t phys,
    uint64_t flags
);

#endif
