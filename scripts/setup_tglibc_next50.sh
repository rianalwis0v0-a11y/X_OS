#!/bin/bash

echo "[Titan] Creating T/Glibc next 50 step structure..."

# Headers
mkdir -p tglibc/include
touch tglibc/include/stddef.h
touch tglibc/include/stdint.h
touch tglibc/include/stdio.h
touch tglibc/include/stdlib.h
touch tglibc/include/string.h
touch tglibc/include/wchar.h


# String library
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
touch tglibc/string/Makefile


# Memory
mkdir -p tglibc/memory

touch tglibc/memory/malloc.c
touch tglibc/memory/free.c
touch tglibc/memory/calloc.c
touch tglibc/memory/realloc.c
touch tglibc/memory/memory.h


# Syscall bridge
mkdir -p tglibc/syscall

touch tglibc/syscall/syscall.h
touch tglibc/syscall/syscall.c
touch tglibc/syscall/syscall_numbers.h
touch tglibc/syscall/write.c
touch tglibc/syscall/read.c
touch tglibc/syscall/open.c
touch tglibc/syscall/close.c
touch tglibc/syscall/exit.c


# stdio
mkdir -p tglibc/stdio

touch tglibc/stdio/stdio.h
touch tglibc/stdio/stdio.c
touch tglibc/stdio/putchar.c
touch tglibc/stdio/puts.c
touch tglibc/stdio/printf.c
touch tglibc/stdio/sprintf.c


# ctype
mkdir -p tglibc/ctype

touch tglibc/ctype/ctype.h
touch tglibc/ctype/ctype.c
touch tglibc/ctype/isalpha.c
touch tglibc/ctype/isdigit.c
touch tglibc/ctype/isspace.c
touch tglibc/ctype/toupper.c
touch tglibc/ctype/tolower.c


# wctype
mkdir -p tglibc/wctype

touch tglibc/wctype/iswctype.c
touch tglibc/wctype/iswctype_l.c
touch tglibc/wctype/wctype.c
touch tglibc/wctype/wctype_l.c
touch tglibc/wctype/wctrans.c
touch tglibc/wctype/wctrans_l.c
touch tglibc/wctype/towctrans.c
touch tglibc/wctype/towctrans_l.c
touch tglibc/wctype/wcfuncs.c
touch tglibc/wctype/wcfuncs_l.c
touch tglibc/wctype/wchar-lookup.h
touch tglibc/wctype/wctype.h
touch tglibc/wctype/Makefile
touch tglibc/wctype/test_wcfuncs.c
touch tglibc/wctype/test_wctype.c
touch tglibc/wctype/Versions


# Main build
touch tglibc/Makefile


echo ""
echo "[Titan] T/Glibc next 50 structure created!"
echo ""

find tglibc -type f | sort

echo ""
echo "Ready for implementation:"
echo "1. Headers"
echo "2. String"
echo "3. Memory"
echo "4. Syscalls"
echo "5. stdio"
echo "6. ctype"
echo "7. wctype"
echo "8. Runtime"
