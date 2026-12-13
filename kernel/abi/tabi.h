#ifndef TITAN_ABI_H
#define TITAN_ABI_H

/*
    Titan/GNU ABI v1.0
*/

#define TABI_VERSION_MAJOR 1
#define TABI_VERSION_MINOR 0

typedef unsigned char       u8;
typedef unsigned short      u16;
typedef unsigned int        u32;
typedef unsigned long long  u64;

typedef signed char         i8;
typedef signed short        i16;
typedef signed int          i32;
typedef signed long long    i64;

#ifdef __SIZEOF_INT128__

typedef unsigned __int128   u128;
typedef __int128            i128;

#endif

typedef u64 xhandle;
typedef u64 xpid;
typedef u64 xtid;
typedef u64 xsize;
typedef u64 xoffset;
typedef u64 xflags;
typedef u64 xresult;

#define X_SUCCESS             0
#define X_ERROR              -1
#define X_INVALID_HANDLE     -2
#define X_INVALID_ARGUMENT   -3
#define X_NOT_FOUND          -4
#define X_ALREADY_EXISTS     -5
#define X_OUT_OF_MEMORY      -6
#define X_ACCESS_DENIED      -7
#define X_NOT_SUPPORTED      -8

#endif