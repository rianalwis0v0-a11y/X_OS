#ifndef TITAN_SYSCALL_FILE_H
#define TITAN_SYSCALL_FILE_H

#include <stdint.h>

long sys_xopen(
    long path,
    long flags,
    long unused
);

long sys_xclose(
    long fd
);

long sys_xreadfile(
    long fd,
    long buffer,
    long size
);

long sys_xwritefile(
    long fd,
    long buffer,
    long size
);

#endif
