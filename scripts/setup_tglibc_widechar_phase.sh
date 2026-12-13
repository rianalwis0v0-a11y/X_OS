#!/bin/bash

echo "[Titan] Creating T/Glibc wide character phase..."

# ==========================
# wcsmbs
# ==========================

mkdir -p tglibc/wcsmbs

cat > tglibc/wcsmbs/wcwidth.h <<'EOF'
#ifndef TITAN_WCWIDTH_H
#define TITAN_WCWIDTH_H

typedef unsigned long wint_t;

int wcwidth(wint_t wc);

#endif
EOF


touch tglibc/wcsmbs/wcwidth.c
touch tglibc/wcsmbs/wmemchr.c
touch tglibc/wcsmbs/wmemcmp.c
touch tglibc/wcsmbs/wmemcpy.c
touch tglibc/wcsmbs/wmemmove.c
touch tglibc/wcsmbs/wmempcpy.c
touch tglibc/wcsmbs/wmemset.c


# ==========================
# Complete wctype bits
# ==========================

mkdir -p tglibc/wctype/bits


cat > tglibc/wctype/bits/wctype-wchar.h <<'EOF'
#ifndef TITAN_WCTYPE_WCHAR_H
#define TITAN_WCTYPE_WCHAR_H

typedef unsigned long wint_t;

typedef unsigned long wctype_t;

typedef unsigned long wctrans_t;

#endif
EOF


touch tglibc/wctype/bug-wctypeh.c


# ==========================
# Wctype implementation files
# ==========================

touch tglibc/wctype/iswctype.c
touch tglibc/wctype/iswctype_l.c
touch tglibc/wctype/wcfuncs.c
touch tglibc/wctype/wcfuncs_l.c

touch tglibc/wctype/towctrans.c
touch tglibc/wctype/towctrans_l.c

touch tglibc/wctype/wctrans.c
touch tglibc/wctype/wctrans_l.c

touch tglibc/wctype/wctype.c
touch tglibc/wctype/wctype_l.c


# ==========================
# Tests
# ==========================

touch tglibc/wctype/test_wcfuncs.c
touch tglibc/wctype/test_wctype.c


# ==========================
# Build files
# ==========================

cat > tglibc/wctype/Makefile <<'EOF'
CC=gcc

all:
	echo "Building Titan wctype"

clean:
	rm -f *.o
EOF


cat > tglibc/wctype/Versions <<'EOF'
TITAN_1.0
{
    global:
        wctype;
        iswctype;
        towctrans;
};
EOF


# ==========================
# Wide char Makefile
# ==========================

cat > tglibc/wcsmbs/Makefile <<'EOF'
CC=gcc

all:
	echo "Building Titan wide character library"

clean:
	rm -f *.o
EOF


echo ""
echo "[Titan] Wide character phase created!"
echo ""

find tglibc/wcsmbs tglibc/wctype -type f | sort

echo ""
echo "Next implementation order:"
echo "1. wchar types"
echo "2. wcwidth"
echo "3. wmem functions"
echo "4. wctype tables"
echo "5. locale support"
echo "6. libc Makefile integration"
