#ifndef LINUX_ABI_H
#define LINUX_ABI_H

long linux_syscall_dispatch(
    long number,
    long a1,
    long a2,
    long a3,
    long a4,
    long a5,
    long a6
);

#endif
