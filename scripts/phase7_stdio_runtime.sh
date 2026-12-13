#!/bin/bash

echo "[Titan] Starting Phase 7: stdio + runtime bridge..."

BASE="tglibc"

mkdir -p $BASE/stdio
mkdir -p $BASE/sys
mkdir -p $BASE/crt
mkdir -p kernel/core/syscall


echo "[1/7] Creating stdio headers..."

cat > $BASE/stdio/stdio.h <<'EOF'
#ifndef TGLIBC_STDIO_H
#define TGLIBC_STDIO_H

int putchar(int c);

int puts(const char* str);

int printf(const char* fmt, ...);

#endif
EOF



echo "[2/7] Creating puts..."

cat > $BASE/stdio/puts.c <<'EOF'
#include "stdio.h"

extern long write(
    int fd,
    const void* buffer,
    unsigned long size
);


int puts(const char* str)
{
    unsigned long len = 0;

    while(str[len])
        len++;


    write(
        1,
        str,
        len
    );


    write(
        1,
        "\n",
        1
    );


    return 0;
}
EOF



echo "[3/7] Creating putchar..."

cat > $BASE/stdio/putchar.c <<'EOF'
#include "stdio.h"

extern long write(
    int fd,
    const void* buffer,
    unsigned long size
);


int putchar(int c)
{
    char ch = c;


    write(
        1,
        &ch,
        1
    );


    return c;
}
EOF



echo "[4/7] Creating syscall write/exit..."

cat > $BASE/sys/write.c <<'EOF'
#include <stddef.h>

#define SYS_WRITE 2


extern long syscall(
    long,
    long,
    long,
    long
);



long write(
    int fd,
    const void* buffer,
    unsigned long size
)
{
    return syscall(
        SYS_WRITE,
        fd,
        (long)buffer,
        size
    );
}
EOF



cat > $BASE/sys/exit.c <<'EOF'
#define SYS_EXIT 1


extern long syscall(
    long,
    long,
    long,
    long
);



void exit(int code)
{
    syscall(
        SYS_EXIT,
        code,
        0,
        0
    );


    while(1);
}
EOF



echo "[5/7] Creating CRT startup..."

cat > $BASE/crt/crt0.c <<'EOF'

extern int main();


void _start()
{
    int result;


    result = main();


    while(1)
    {
    }
}

EOF



echo "[6/7] Creating kernel syscall handlers..."

cat > kernel/core/syscall/syscall_stdio.c <<'EOF'

#include <stdint.h>


extern void terminal_write(
    const char* buffer,
    uint64_t length
);



long sys_write(
    int fd,
    const char* buffer,
    uint64_t size
)
{
    if(fd != 1)
        return -1;


    terminal_write(
        buffer,
        size
    );


    return size;
}

EOF



echo "[7/7] Updating libc build..."

cat > $BASE/Makefile <<'EOF'

OBJS = \
stdio/puts.o \
stdio/putchar.o \
sys/syscall.o \
sys/write.o \
sys/exit.o \
sys/errno.o \
stdlib/malloc.o \
stdlib/free.o \
crt/crt0.o


libtglibc.a: $(OBJS)
	ar rcs $@ $(OBJS)


clean:
	rm -f $(OBJS) libtglibc.a

EOF



cat > PHASE7_STATUS.txt <<'EOF'
Titan Phase 7 Complete

Added:

[x] stdio.h
[x] puts()
[x] putchar()
[x] write syscall wrapper
[x] exit()
[x] crt0 startup
[x] kernel write bridge
[x] libc build update


Next:

1. ELF process creation
2. user stack builder
3. ELF memory mapping
4. argv/env support
5. first user program
EOF


echo ""
echo "=============================="
echo " Titan Phase 7 COMPLETE"
echo "=============================="
cat PHASE7_STATUS.txt
