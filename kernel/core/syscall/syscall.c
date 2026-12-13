#include "../../abi/tabi.h"
#include "syscall.h"
#include "../../abi/syscalls.h"


long titan_syscall_handler(
    long number,
    long a1,
    long a2,
    long a3,
    long a4,
    long a5,
    long a6
)
{
    /*
        Titan ABI numbers are
        stored in the upper range.
    */

    if(number >= 0x10000)
    {
        return titan_syscall_dispatch(
            number,
            a1,
            a2,
            a3
        );
    }


    /*
        Everything else goes
        to Linux compatibility.
    */

    return linux_syscall_dispatch(
        number,
        a1,
        a2,
        a3,
        a4,
        a5,
        a6
    );
}


void syscall_init(void)
{
    /*
        Initialize syscall subsystem

        Linux ABI and Titan ABI
        are ready after this point.
    */

    volatile int syscall_ready = 1;
    (void)syscall_ready;
}





/*
    Titan syscall subsystem initialization
*/


