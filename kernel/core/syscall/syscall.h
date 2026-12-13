#ifndef TITAN_SYSCALL_H
#define TITAN_SYSCALL_H

#include <stdint.h>


/*
    Main syscall entry

    Routes:
      Linux ABI
      Titan ABI
*/

long titan_syscall_handler(
    long number,
    long a1,
    long a2,
    long a3,
    long a4,
    long a5,
    long a6
);



/*
    Titan native ABI dispatcher
*/

long titan_syscall_dispatch(
    long id,
    long arg1,
    long arg2,
    long arg3
);



/*
    Linux compatibility layer entry

    Implemented in:
    kernel/compat/linux/
*/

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

void syscall_init(void);


void syscall_init(void);



void syscall_init(void);


void syscall_init(void);


void syscall_init(void);

