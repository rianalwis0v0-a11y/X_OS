#!/bin/bash

echo "[Titan] Creating T/Glibc widechar 100-step phase..."

# ==========================
# wchar core
# ==========================

mkdir -p tglibc/wchar
mkdir -p tglibc/wcsmbs
mkdir -p tglibc/locale


touch tglibc/wchar/wchar.h
touch tglibc/wchar/wint.h
touch tglibc/wchar/wctype_types.h

touch tglibc/wchar/btowc.c
touch tglibc/wchar/wctob.c
touch tglibc/wchar/mbtowc.c
touch tglibc/wchar/wctomb.c


# ==========================
# wcwidth
# ==========================

cat > tglibc/wcsmbs/wcwidth.h <<'EOF'
#ifndef TITAN_WCWIDTH_H
#define TITAN_WCWIDTH_H

typedef unsigned long wint_t;

int wcwidth(wint_t wc);
int wcswidth(const wint_t *s, unsigned long n);

#endif
EOF


touch tglibc/wcsmbs/wcwidth.c
touch tglibc/wcsmbs/wcswidth.c


# ==========================
# wmem functions
# ==========================

touch tglibc/wcsmbs/wmemchr.c
touch tglibc/wcsmbs/wmemcmp.c
touch tglibc/wcsmbs/wmemcpy.c
touch tglibc/wcsmbs/wmemmove.c
touch tglibc/wcsmbs/wmempcpy.c
touch tglibc/wcsmbs/wmemset.c


# ==========================
# Unicode tables
# ==========================

mkdir -p tglibc/unicode

touch tglibc/unicode/unicode_table.c
touch tglibc/unicode/unicode_table.h
touch tglibc/unicode/categories.c
touch tglibc/unicode/casefold.c


# ==========================
# wctype
# ==========================

mkdir -p tglibc/wctype/bits


touch tglibc/wctype/bits/wctype-wchar.h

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

touch tglibc/wctype/bug-wctypeh.c

touch tglibc/wctype/test_wcfuncs.c
touch tglibc/wctype/test_wctype.c


# ==========================
# Locale foundation
# ==========================

touch tglibc/locale/locale.h
touch tglibc/locale/setlocale.c
touch tglibc/locale/locale.c
touch tglibc/locale/locale_data.c


# ==========================
# Error handling
# ==========================

mkdir -p tglibc/error

touch tglibc/error/errno.c
touch tglibc/error/strerror.c


# ==========================
# libc root build
# ==========================

cat > tglibc/Makefile <<'EOF'
CC=gcc
AR=ar

SUBDIRS = \
string \
memory \
syscall \
stdio \
ctype \
wctype \
wcsmbs \
wchar \
locale

all:
	echo "Building Titan GNU C Library"

clean:
	rm -rf build
EOF


# ==========================
# Module build files
# ==========================

for dir in \
string \
memory \
syscall \
stdio \
ctype \
wctype \
wcsmbs \
wchar \
locale
do
    mkdir -p tglibc/$dir
    cat > tglibc/$dir/Makefile <<EOF
CC=gcc

all:
	echo Building $dir

clean:
	rm -f *.o
EOF
done


# ==========================
# Version exports
# ==========================

touch tglibc/wctype/Versions
touch tglibc/wcsmbs/Versions
touch tglibc/locale/Versions


echo ""
echo "[Titan] Widechar 100-step phase created!"
echo ""

find tglibc -type f | sort

echo ""
echo "Next implementation:"
echo "1. Implement wchar types"
echo "2. Implement wcwidth"
echo "3. Implement wmem"
echo "4. Add Unicode tables"
echo "5. Add locale"
echo "6. Build libc.a"
echo "7. Connect to ELF loader"
