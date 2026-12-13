#include "../../abi/tabi.h"
#include "../../abi/syscalls.h"
#include "../../memory/memory.h"


long sys_xmeminfo(void)
{
    /*
        Memory statistics are provided
        by the memory manager.

        Current ABI returns available
        information when implemented.
    */

    return 0;
}
