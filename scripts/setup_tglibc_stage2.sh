#!/bin/bash

echo "[Titan] Expanding T/Glibc architecture..."

mkdir -p tglibc/wctype
mkdir -p tglibc/ctype
mkdir -p tglibc/string
mkdir -p tglibc/stdio
mkdir -p tglibc/stdlib
mkdir -p tglibc/time
mkdir -p tglibc/locale
mkdir -p tglibc/math
mkdir -p tglibc/include


# =====================
# wctype module
# =====================

touch tglibc/wctype/iswctype_l.c
touch tglibc/wctype/Makefile
touch tglibc/wctype/test_wcfuncs.c
touch tglibc/wctype/test_wctype.c
touch tglibc/wctype/towctrans.c
touch tglibc/wctype/towctrans_l.c
touch tglibc/wctype/Versions
touch tglibc/wctype/wcfuncs.c
touch tglibc/wctype/wcfuncs_l.c
touch tglibc/wctype/wchar-lookup.h
touch tglibc/wctype/wctrans.c
touch tglibc/wctype/wctrans_l.c
touch tglibc/wctype/wctype.c
touch tglibc/wctype/wctype.h
touch tglibc/wctype/wctype_l.c


# =====================
# ctype
# =====================

touch tglibc/ctype/ctype.c
touch tglibc/ctype/ctype.h
touch tglibc/ctype/isalpha.c
touch tglibc/ctype/isdigit.c
touch tglibc/ctype/toupper.c
touch tglibc/ctype/tolower.c


# =====================
# string
# =====================

touch tglibc/string/string.c
touch tglibc/string/string.h
touch tglibc/string/memcpy.c
touch tglibc/string/memset.c
touch tglibc/string/strlen.c
touch tglibc/string/strcmp.c


# =====================
# stdio
# =====================

touch tglibc/stdio/stdio.c
touch tglibc/stdio/stdio.h
touch tglibc/stdio/printf.c
touch tglibc/stdio/fopen.c


# =====================
# stdlib
# =====================

touch tglibc/stdlib/stdlib.c
touch tglibc/stdlib/stdlib.h
touch tglibc/stdlib/malloc.c
touch tglibc/stdlib/free.c
touch tglibc/stdlib/exit.c


# =====================
# headers
# =====================

touch tglibc/include/stdint.h
touch tglibc/include/stddef.h
touch tglibc/include/stdio.h
touch tglibc/include/stdlib.h
touch tglibc/include/string.h
touch tglibc/include/wchar.h


# =====================
# Build files
# =====================

touch tglibc/Makefile


echo ""
echo "[Titan] T/Glibc stage 2 complete"
echo ""

find tglibc -type f | sort

echo ""
echo "Next implementation order:"
echo "1. stddef/stdint headers"
echo "2. string functions"
echo "3. memory allocator bridge"
echo "4. stdio kernel syscall bridge"
echo "5. ctype"
echo "6. wctype"
echo "7. startup runtime"
echo "8. linker integration"
