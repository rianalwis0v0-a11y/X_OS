#!/bin/bash

echo "[Titan] Starting GNU libc Phase 1-3 generator..."

ROOT="tglibc"

# --------------------------
# Helper
# --------------------------

create_file()
{
    FILE=$1

    if [ ! -f "$FILE" ]; then
        mkdir -p "$(dirname "$FILE")"

        cat > "$FILE" <<EOF
/*
 Titan GNU Library
 Module: $(basename "$FILE")

 TODO: implement
*/
EOF

        echo "Created $FILE"
    else
        echo "Exists $FILE"
    fi
}


# --------------------------
# Phase 1
# wchar foundation
# --------------------------

echo "[1/3] wchar foundation"


mkdir -p $ROOT/wchar
mkdir -p $ROOT/include


create_file $ROOT/include/wchar.h
create_file $ROOT/include/wctype.h
create_file $ROOT/include/locale.h

create_file $ROOT/wchar/wchar.c
create_file $ROOT/wchar/wint.c
create_file $ROOT/wchar/mbtowc.c
create_file $ROOT/wchar/wctomb.c
create_file $ROOT/wchar/btowc.c
create_file $ROOT/wchar/wctob.c


# --------------------------
# Phase 2
# Unicode
# --------------------------

echo "[2/3] Unicode engine"


mkdir -p $ROOT/unicode


create_file $ROOT/unicode/unicode_table.c
create_file $ROOT/unicode/unicode_table.h
create_file $ROOT/unicode/categories.c
create_file $ROOT/unicode/casefold.c
create_file $ROOT/unicode/lowercase.c
create_file $ROOT/unicode/uppercase.c
create_file $ROOT/unicode/digits.c


# --------------------------
# Phase 3
# wctype
# --------------------------

echo "[3/3] wctype completion"


mkdir -p $ROOT/wctype/bits


create_file $ROOT/wctype/wctype.h
create_file $ROOT/wctype/wctype.c
create_file $ROOT/wctype/wctype_l.c

create_file $ROOT/wctype/iswctype.c
create_file $ROOT/wctype/iswctype_l.c

create_file $ROOT/wctype/iswalpha.c
create_file $ROOT/wctype/iswdigit.c
create_file $ROOT/wctype/iswspace.c
create_file $ROOT/wctype/iswupper.c
create_file $ROOT/wctype/iswlower.c

create_file $ROOT/wctype/towctrans.c
create_file $ROOT/wctype/towctrans_l.c

create_file $ROOT/wctype/towupper.c
create_file $ROOT/wctype/towlower.c

create_file $ROOT/wctype/wctrans.c
create_file $ROOT/wctype/wctrans_l.c

create_file $ROOT/wctype/wchar-lookup.h

create_file $ROOT/wctype/wcfuncs.c
create_file $ROOT/wctype/wcfuncs_l.c

create_file $ROOT/wctype/Versions

create_file $ROOT/wctype/Makefile


# --------------------------
# Tests
# --------------------------

mkdir -p $ROOT/tests


create_file $ROOT/tests/test_wchar.c
create_file $ROOT/tests/test_unicode.c
create_file $ROOT/tests/test_wctype.c


# --------------------------
# Makefiles
# --------------------------

for DIR in wchar unicode wctype
do

if [ ! -f "$ROOT/$DIR/Makefile" ]; then

cat > "$ROOT/$DIR/Makefile" <<EOF
CC=gcc
CFLAGS=-ffreestanding -Wall

all:
	@echo Building Titan $DIR

clean:
	rm -f *.o

EOF

fi

done


# --------------------------
# Summary
# --------------------------

echo ""
echo "================================="
echo " Titan GNU Phase 1-3 complete"
echo "================================="
echo ""

echo "Created tree:"
find $ROOT/wchar $ROOT/unicode $ROOT/wctype -type f | sort


echo ""
echo "Next:"
echo "Phase 4:"
echo " - wcsmbs"
echo " - wcwidth"
echo " - wmem functions"
echo " - wide string runtime"
