#ifndef TITAN_SYSCALL_PROCESS_H
#define TITAN_SYSCALL_PROCESS_H

#include <stdint.h>

long sys_xfork(void);

long sys_xwait(
    long pid
);

long sys_xgetpid(void);

long sys_xsleep(
    long ticks
);

long sys_xexec(
    long path,
    long args,
    long env
);

long sys_xexit(
    long code
);

#endif
