#!/bin/bash

set -e

echo "[Titan] Starting T/Glibc Phase 4 + 5..."

BASE=tglibc

mkdir -p \
$BASE/wcsmbs \
$BASE/include \
$BASE/stdlib \
$BASE/string \
$BASE/runtime \
$BASE/syscall


echo "[1/8] Creating wchar support..."

cat > $BASE/include/wchar.h <<'EOF'
#ifndef TGLIBC_WCHAR_H
#define TGLIBC_WCHAR_H

typedef unsigned int wchar_t;

typedef unsigned long size_t;

int wcwidth(wchar_t c);

wchar_t towlower(wchar_t c);
wchar_t towupper(wchar_t c);

#endif
EOF


echo "[2/8] Creating wcwidth..."

cat > $BASE/wcsmbs/wcwidth.c <<'EOF'
#include "../include/wchar.h"

int wcwidth(wchar_t c)
{
    if(c == 0)
        return 0;

    if(c < 32)
        return -1;

    return 1;
}
EOF


echo "[3/8] Creating wmem functions..."

cat > $BASE/wcsmbs/wmem.c <<'EOF'
#include "../include/wchar.h"

typedef unsigned long size_t;


wchar_t*
wmemset(
    wchar_t* dst,
    wchar_t c,
    size_t n
)
{
    for(size_t i=0;i<n;i++)
        dst[i]=c;

    return dst;
}



wchar_t*
wmemcpy(
    wchar_t* dst,
    const wchar_t* src,
    size_t n
)
{
    for(size_t i=0;i<n;i++)
        dst[i]=src[i];

    return dst;
}



int
wmemcmp(
const wchar_t* a,
const wchar_t* b,
size_t n)
{
    for(size_t i=0;i<n;i++)
    {
        if(a[i]!=b[i])
            return a[i]-b[i];
    }

    return 0;
}
EOF



echo "[4/8] Creating Unicode tables..."

cat > $BASE/wctype/unicode_table.c <<'EOF'
#include "../include/wchar.h"

int unicode_is_upper(wchar_t c)
{
    return c >= 'A' && c <= 'Z';
}


int unicode_is_lower(wchar_t c)
{
    return c >= 'a' && c <= 'z';
}
EOF



echo "[5/8] Creating locale layer..."

cat > $BASE/wctype/locale.c <<'EOF'
typedef struct
{
    const char* name;

} locale_t;


locale_t C_locale =
{
    "C"
};
EOF



echo "[6/8] Creating syscall bridge..."

cat > $BASE/syscall/syscall.c <<'EOF'
#include <stdint.h>


long tglibc_syscall(
long id,
long a,
long b,
long c)
{
    return -1;
}
EOF



echo "[7/8] Creating runtime startup..."

cat > $BASE/runtime/crt0.c <<'EOF'

void main();


void _start()
{
    main();

    while(1);
}
EOF



echo "[8/8] Creating libc Makefile..."

cat > $BASE/Makefile <<'EOF'

CC=gcc

OBJS= \
wcsmbs/wcwidth.o \
wcsmbs/wmem.o \
wctype/unicode_table.o \
wctype/locale.o \
syscall/syscall.o \
runtime/crt0.o


all:
	$(CC) -c $(OBJS)
	ar rcs libtglibc.a *.o


clean:
	rm -f *.o libtglibc.a
EOF



echo
echo "================================"
echo " T/Glibc Phase 4 + 5 CREATED"
echo "================================"
echo
echo "Next:"
echo "1. connect malloc()"
echo "2. connect stdio"
echo "3. add ELF libc loading"
echo "4. create /lib/libtglibc.a"
echo "5. build first user program"

