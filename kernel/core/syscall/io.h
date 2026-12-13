#ifndef TITAN_SYSCALL_IO_H
#define TITAN_SYSCALL_IO_H

#include <stdint.h>

long sys_xwrite(
    long handle,
    long buffer,
    long size
);

long sys_xread(
    long handle,
    long buffer,
    long size
);

#endif
