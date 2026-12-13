#ifndef LINUX_SYSCALL_H
#define LINUX_SYSCALL_H


/*
    Titan Linux Compatibility ABI

    Linux syscall numbers mapped
    into the Titan kernel compatibility layer.
*/


/*
    File and IO
*/

#define LINUX_SYS_READ             0
#define LINUX_SYS_WRITE            1
#define LINUX_SYS_CLOSE            3

#define LINUX_SYS_STAT             4
#define LINUX_SYS_FSTAT            5
#define LINUX_SYS_LSTAT            6

#define LINUX_SYS_MMAP             9
#define LINUX_SYS_MUNMAP           11
#define LINUX_SYS_BRK              12


/*
    Process
*/

#define LINUX_SYS_NANOSLEEP        35
#define LINUX_SYS_GETPID           39
#define LINUX_SYS_GETPPID          110

#define LINUX_SYS_EXECVE           59
#define LINUX_SYS_EXIT             60



/*
    Filesystem
*/

#define LINUX_SYS_OPENAT           257



/*
    System information
*/

#define LINUX_SYS_UNAME            63

#define LINUX_SYS_CLOCK_GETTIME    228



#endif
