#include "../../abi/tabi.h"
#include "../../abi/syscalls.h"


long sys_xread(
    long handle,
    long buffer,
    long size
)
{
    /*
        Keyboard driver will connect here.
    */

    return 0;
}
