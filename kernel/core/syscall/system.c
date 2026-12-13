#include "../../abi/tabi.h"
#include "../../abi/syscalls.h"
#include "../../version.h"


long sys_xget_version(void)
{
    return TITAN_ABI_VERSION;
}
