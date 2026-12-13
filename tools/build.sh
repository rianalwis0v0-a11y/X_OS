
#!/bin/bash

echo Building XBOOT...
nasm ../boot/xboot_v4.asm -f bin -o ../build/xboot.bin

echo Building Kernel...
gcc -m32 -ffreestanding -c ../kernel/core/kernel.c -o kernel.o
ld -m elf_i386 -Ttext 0x1000 --oformat binary kernel.o -o ../build/kernel.bin

echo Creating disk image...
cat ../build/xboot.bin ../build/kernel.bin > ../build/xos.img

echo Build finished: build/xos.img
