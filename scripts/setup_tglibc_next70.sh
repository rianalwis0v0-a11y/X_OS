#!/bin/bash

echo "[Titan] Creating T/Glibc next 70 step architecture..."

# =========================
# Headers
# =========================

mkdir -p tglibc/include

touch tglibc/include/assert.h
touch tglibc/include/errno.h
touch tglibc/include/limits.h
touch tglibc/include/stdarg.h
touch tglibc/include/stdbool.h
touch tglibc/include/stddef.h
touch tglibc/include/stdint.h
touch tglibc/include/stdlib.h
touch tglibc/include/string.h
touch tglibc/include/stdio.h
touch tglibc/include/wchar.h


# =========================
# String
# =========================

mkdir -p tglibc/string

touch tglibc/string/memcpy.c
touch tglibc/string/memmove.c
touch tglibc/string/memset.c
touch tglibc/string/memcmp.c
touch tglibc/string/strlen.c
touch tglibc/string/strcpy.c
touch tglibc/string/strncpy.c
touch tglibc/string/strcmp.c
touch tglibc/string/strncmp.c
touch tglibc/string/strcat.c
touch tglibc/string/strchr.c
touch tglibc/string/strstr.c


# =========================
# Memory
# =========================

mkdir -p tglibc/memory

touch tglibc/memory/malloc.c
touch tglibc/memory/free.c
touch tglibc/memory/calloc.c
touch tglibc/memory/realloc.c
touch tglibc/memory/heap.c
touch tglibc/memory/memory.h


# =========================
# Syscall layer
# =========================

mkdir -p tglibc/syscall

touch tglibc/syscall/syscall.h
touch tglibc/syscall/syscall.c
touch tglibc/syscall/numbers.h
touch tglibc/syscall/write.c
touch tglibc/syscall/read.c
touch tglibc/syscall/open.c
touch tglibc/syscall/close.c
touch tglibc/syscall/exit.c


# =========================
# stdio
# =========================

mkdir -p tglibc/stdio

touch tglibc/stdio/stdio.h
touch tglibc/stdio/file.c
touch tglibc/stdio/printf.c
touch tglibc/stdio/vprintf.c
touch tglibc/stdio/puts.c
touch tglibc/stdio/putchar.c
touch tglibc/stdio/getchar.c


# =========================
# ctype
# =========================

mkdir -p tglibc/ctype

touch tglibc/ctype/ctype.h
touch tglibc/ctype/table.c
touch tglibc/ctype/isalpha.c
touch tglibc/ctype/isdigit.c
touch tglibc/ctype/islower.c
touch tglibc/ctype/isupper.c
touch tglibc/ctype/isspace.c
touch tglibc/ctype/toupper.c
touch tglibc/ctype/tolower.c


# =========================
# wctype
# =========================

mkdir -p tglibc/wctype

touch tglibc/wctype/wctype.h
touch tglibc/wctype/wctype.c
touch tglibc/wctype/wctype_l.c
touch tglibc/wctype/iswctype.c
touch tglibc/wctype/iswctype_l.c
touch tglibc/wctype/wctrans.c
touch tglibc/wctype/wctrans_l.c
touch tglibc/wctype/towctrans.c
touch tglibc/wctype/towctrans_l.c
touch tglibc/wctype/wcfuncs.c
touch tglibc/wctype/wcfuncs_l.c
touch tglibc/wctype/wchar-lookup.h


# =========================
# Runtime
# =========================

mkdir -p tglibc/runtime

touch tglibc/runtime/crt0.c
touch tglibc/runtime/start.c
touch tglibc/runtime/init.c
touch tglibc/runtime/exit.c
touch tglibc/runtime/ctors.c
touch tglibc/runtime/dtors.c


# =========================
# Build
# =========================

touch tglibc/Makefile


echo ""
echo "[Titan] Next 70 T/Glibc modules created!"
echo ""

find tglibc -type f | sort

echo ""
echo "Next implementation:"
echo "1. stddef/stdint"
echo "2. string"
echo "3. syscall ABI"
echo "4. malloc bridge"
echo "5. stdio"
echo "6. ctype"
echo "7. wctype"
echo "8. crt0 runtime"
