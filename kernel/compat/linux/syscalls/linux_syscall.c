#include "../../../abi/syscalls.h"
#include "../../../abi/tabi.h"
#include "../include/linux/syscall.h"

#include "../../../core/syscall/syscall.h"

#include "../../../core/syscall/io.h"
#include "../../../core/syscall/file.h"
#include "../../../core/syscall/process.h"

#include "../../../memory/memory.h"


/*
    Titan Linux syscall compatibility layer

    Linux ABI
        |
        v
    Titan kernel ABI
*/


long linux_syscall_dispatch(
    long number,
    long a1,
    long a2,
    long a3,
    long a4,
    long a5,
    long a6
)
{
    switch(number)
    {

        /*
            POSIX IO
        */

        case LINUX_SYS_WRITE:

            return sys_xwrite(
                a1,
                a2,
                a3
            );


        case LINUX_SYS_READ:

            return sys_xread(
                a1,
                a2,
                a3
            );



        /*
            Files
        */

        case LINUX_SYS_OPENAT:

            return sys_xopen(
                a2,
                a3,
                a4
            );


        case LINUX_SYS_CLOSE:

            return sys_xclose(
                a1
            );



        /*
            Memory
        */

        case LINUX_SYS_BRK:
        {
            void *memory =
                kmalloc(
                    (uint64_t)a1
                );


            if(!memory)
                return -1;


            return (long)memory;
        }



        case LINUX_SYS_MMAP:
        {
            void *memory =
                kmalloc(
                    (uint64_t)a2
                );


            if(!memory)
                return -1;


            return (long)memory;
        }



        case LINUX_SYS_MUNMAP:

            kfree(
                (void*)a1
            );

            return 0;



        /*
            Process
        */

        case LINUX_SYS_GETPID:

            return sys_xgetpid();



        case LINUX_SYS_EXIT:

            return sys_xexit(
                a1
            );



        case LINUX_SYS_EXECVE:

            return sys_xexec(
                a1,
                a2,
                a3
            );



        case LINUX_SYS_NANOSLEEP:

            return sys_xsleep(
                a1
            );



        default:

            return X_NOT_SUPPORTED;
    }
}
