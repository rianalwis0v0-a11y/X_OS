#include "../../abi/tabi.h"
#include "../../abi/syscalls.h"

#include "../process/process.h"



static uint64_t current_pid = 1;



long sys_xfork(void)
{
    /*
        Fork requires address-space cloning.
        Titan process manager does not expose
        clone support yet.
    */

    return X_NOT_SUPPORTED;
}



long sys_xwait(
    long pid
)
{
    titan_process_t *process =
        process_get(
            (uint64_t)pid
        );


    if(!process)
        return X_ERROR;


    while(process->state != PROCESS_STOPPED)
    {
        /*
            Scheduler will replace
        */
        break;
    }


    return process->exit_code;
}



long sys_xgetpid(void)
{
    return current_pid;
}



long sys_xsleep(
    long ticks
)
{
    (void)ticks;


    /*
        Scheduler timer hook.
        No fake sleeping.
    */

    return X_NOT_SUPPORTED;
}



long sys_xexec(
    long path,
    long args,
    long env
)
{
    (void)path;
    (void)args;
    (void)env;


    /*
        ELF loader connection point.
        Requires user address space setup.
    */

    return X_NOT_SUPPORTED;
}



long sys_xexit(
    long code
)
{
    titan_process_t *process =
        process_get(
            current_pid
        );


    if(!process)
        return X_ERROR;


    process->exit_code =
        (int)code;


    process->state =
        PROCESS_STOPPED;


    return X_SUCCESS;
}
