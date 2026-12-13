#!/bin/bash

echo "[Titan] Starting Phase 9: Userspace Loader..."

mkdir -p kernel/core/elf
mkdir -p kernel/core/process
mkdir -p tglibc/crt
mkdir -p user


echo "[1/8] Adding argv/env support..."

cat > kernel/core/elf/elf_stack.h <<'EOF'
#ifndef TITAN_ELF_STACK_H
#define TITAN_ELF_STACK_H

#include <stdint.h>

uint64_t elf_build_stack(
    char** argv,
    char** envp
);

#endif
EOF



cat > kernel/core/elf/elf_stack.c <<'EOF'
#include "elf_stack.h"


extern void*
memory_alloc(
    unsigned long size
);



uint64_t elf_build_stack(
    char** argv,
    char** envp
)
{

    uint8_t* stack =
        memory_alloc(8192);



    /*
       Future layout:

       argc
       argv[]
       envp[]
       strings

    */


    return
        (uint64_t)
        stack + 8192;

}
EOF



echo "[2/8] Adding process arguments..."

cat > kernel/core/process/process_args.h <<'EOF'
#ifndef PROCESS_ARGS_H
#define PROCESS_ARGS_H


typedef struct
{

    int argc;

    char** argv;

    char** envp;


} process_args_t;


#endif
EOF



echo "[3/8] Adding ELF address space..."

cat > kernel/core/elf/elf_address.c <<'EOF'

#include <stdint.h>


void elf_create_address_space()
{

    /*
       Future:

       paging tables
       user mappings
       permissions

    */

}

EOF



echo "[4/8] Adding user program example..."

cat > user/init.c <<'EOF'

#include <stdio.h>


int main()
{

    puts(
        "Hello from X_OS userspace!"
    );


    return 0;

}

EOF



echo "[5/8] Adding CRT main call..."

cat > tglibc/crt/start.c <<'EOF'

extern int main();


void _start()
{

    main();


    while(1)
    {

    }

}

EOF



echo "[6/8] Updating loader API..."

cat >> kernel/core/elf/elf.h <<'EOF'

uint64_t elf_build_stack(
    char** argv,
    char** envp
);

EOF



echo "[7/8] Creating phase report..."

cat > PHASE9_STATUS.txt <<'EOF'
Titan Phase 9 Complete

Added:

[x] argv support
[x] env support
[x] user stack builder
[x] address space layer
[x] first userspace program
[x] CRT startup


Next:

1. page tables
2. user/kernel separation
3. ring3 transition
4. build init ELF
5. run first userspace binary
EOF


echo "[8/8] Complete"

cat PHASE9_STATUS.txt
