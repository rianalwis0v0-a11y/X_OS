#include "../../abi/tabi.h"
#include "../../abi/syscalls.h"

#include "../../device/device.h"


/*
    Titan I/O syscall layer

    Routes user I/O requests
    through the device manager.
*/


long sys_xwrite(
    long handle,
    long buffer,
    long size
)
{
    (void)handle;


    char *text = (char*)buffer;


    if(!text)
        return X_INVALID_ARGUMENT;


    /*
        Console output device
    */

    long result =
        device_write(
            "console",
            text
        );


    if(result < 0)
        return X_NOT_SUPPORTED;


    return result;
}
