#!/bin/bash

echo "[Titan] Starting Phase 6: T/Glibc Kernel Bridge..."

BASE="tglibc"

mkdir -p $BASE/stdlib
mkdir -p $BASE/sys
mkdir -p $BASE/include

echo "[1/6] Creating malloc bridge..."

cat > $BASE/stdlib/malloc.c <<'EOF'
#include <stddef.h>

extern void* syscall_alloc(size_t size);

void* malloc(size_t size)
{
    return syscall_alloc(size);
}
EOF


cat > $BASE/stdlib/free.c <<'EOF'
#include <stddef.h>

extern void syscall_free(void* ptr);

void free(void* ptr)
{
    syscall_free(ptr);
}
EOF



echo "[2/6] Creating syscall ABI..."

cat > $BASE/sys/syscall.h <<'EOF'
#ifndef TGLIBC_SYSCALL_H
#define TGLIBC_SYSCALL_H


#define SYS_EXIT    1
#define SYS_WRITE   2
#define SYS_ALLOC   3
#define SYS_FREE    4


long syscall(
    long number,
    long arg1,
    long arg2,
    long arg3
);


void* syscall_alloc(
    unsigned long size
);


void syscall_free(
    void* ptr
);


#endif
EOF



cat > $BASE/sys/syscall.c <<'EOF'
#include "syscall.h"


long syscall(
    long number,
    long a,
    long b,
    long c
)
{

    /*
        Future:
        CPU syscall instruction
        -> kernel handler
    */


    return 0;
}



void* syscall_alloc(
    unsigned long size
)
{

    return (void*)
        syscall(
            SYS_ALLOC,
            size,
            0,
            0
        );

}



void syscall_free(
    void* ptr
)
{

    syscall(
        SYS_FREE,
        (long)ptr,
        0,
        0
    );

}
EOF



echo "[3/6] Creating errno..."

cat > $BASE/include/errno.h <<'EOF'
#ifndef TGLIBC_ERRNO_H
#define TGLIBC_ERRNO_H


extern int errno;


#define ENOMEM 12
#define EINVAL 22


#endif
EOF


cat > $BASE/sys/errno.c <<'EOF'
int errno;
EOF




echo "[4/6] Creating kernel syscall bridge header..."

mkdir -p kernel/core/syscall


cat > kernel/core/syscall/syscall_memory.h <<'EOF'
#ifndef TITAN_SYSCALL_MEMORY_H
#define TITAN_SYSCALL_MEMORY_H


void* sys_alloc(unsigned long size);

void sys_free(void* ptr);


#endif
EOF




cat > kernel/core/syscall/syscall_memory.c <<'EOF'
#include "../../memory/memory.h"


void* sys_alloc(
    unsigned long size
)
{
    return memory_alloc(size);
}



void sys_free(
    void* ptr
)
{
    memory_free(ptr);
}
EOF




echo "[5/6] Updating libc Makefile..."

cat > $BASE/Makefile <<'EOF'

OBJS = \
stdlib/malloc.o \
stdlib/free.o \
sys/syscall.o \
sys/errno.o


libtglibc.a: $(OBJS)
	ar rcs $@ $(OBJS)


clean:
	rm -f *.o libtglibc.a

EOF



echo "[6/6] Creating phase report..."

cat > PHASE6_STATUS.txt <<'EOF'
Titan Phase 6 Complete

Added:

[x] malloc bridge
[x] free bridge
[x] syscall ABI
[x] errno support
[x] kernel memory syscall layer

Next:

1. stdio bridge
2. write syscall
3. crt0 startup
4. ELF user process loader
5. build libtglibc.a
EOF


echo ""
echo "================================"
echo " Titan Phase 6 COMPLETE"
echo "================================"
echo ""
cat PHASE6_STATUS.txt
