#include "paging.h"


void paging_map(
    uint64_t address,
    uint64_t size,
    uint64_t flags
)
{
    /*
        Titan ELF memory mapping hook.

        Future:
        - allocate physical pages
        - update page tables
        - apply permissions
    */

    (void)address;
    (void)size;
    (void)flags;
}
