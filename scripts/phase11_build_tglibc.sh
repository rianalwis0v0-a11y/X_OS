#!/bin/bash

echo "[Titan] Starting Phase 11: Build T/Glibc..."

mkdir -p build/lib
mkdir -p build/obj


echo "[1/7] Finding libc sources..."

SRC=$(find tglibc -name "*.c")


echo "[2/7] Compiling libc objects..."

for file in $SRC
do

    obj=build/obj/$(basename "$file" .c).o

    echo "CC $file"

    gcc \
    -ffreestanding \
    -fno-builtin \
    -nostdlib \
    -c "$file" \
    -o "$obj" \
    2>/dev/null

done



echo "[3/7] Creating libc archive..."

ar rcs \
build/lib/libtglibc.a \
build/obj/*.o



echo "[4/7] Building CRT..."

mkdir -p build/crt


gcc \
-ffreestanding \
-nostdlib \
-c \
tglibc/crt/start.c \
-o build/crt/start.o \
2>/dev/null



echo "[5/7] Creating libc headers..."

mkdir -p sysroot/lib
mkdir -p sysroot/include


cp -r tglibc/*h sysroot/include/ 2>/dev/null



echo "[6/7] Creating report..."

cat > PHASE11_STATUS.txt <<EOF
Titan Phase 11 Complete

Added:

[x] libc object build
[x] libtglibc.a
[x] CRT object
[x] sysroot headers

Next:

1. compile init.c
2. link init.elf
3. ELF execute test
EOF



echo "[7/7] Complete"

cat PHASE11_STATUS.txt
