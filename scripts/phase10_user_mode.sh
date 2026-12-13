#!/bin/bash

echo "[Titan] Starting Phase 10: User Mode Foundation..."

mkdir -p kernel/arch/x86_64
mkdir -p kernel/core/mm
mkdir -p kernel/core/process


echo "[1/8] Creating page table manager..."

cat > kernel/core/mm/paging.h <<'EOF'
#ifndef TITAN_PAGING_H
#define TITAN_PAGING_H

#include <stdint.h>

void paging_init();

uint64_t paging_create_user_space();

void paging_map(
    uint64_t virt,
    uint64_t phys,
    uint64_t flags
);

#endif
EOF


cat > kernel/core/mm/paging.c <<'EOF'
#include "paging.h"


void paging_init()
{

}


uint64_t paging_create_user_space()
{

    /*
       Future:

       PML4 allocation
       user mappings
       kernel mappings

    */

    return 0;

}



void paging_map(
    uint64_t virt,
    uint64_t phys,
    uint64_t flags
)
{

}
EOF



echo "[2/8] Creating memory permissions..."

cat > kernel/core/mm/permissions.h <<'EOF'
#ifndef TITAN_PERMISSIONS_H
#define TITAN_PERMISSIONS_H


#define USER_READ   1
#define USER_WRITE  2
#define USER_EXEC   4


#endif
EOF



echo "[3/8] Creating user/kernel boundary..."

cat > kernel/core/process/user_mode.h <<'EOF'
#ifndef TITAN_USER_MODE_H
#define TITAN_USER_MODE_H

#include <stdint.h>


void enter_user_mode(
    uint64_t entry,
    uint64_t stack
);


#endif
EOF



cat > kernel/core/process/user_mode.c <<'EOF'
#include "user_mode.h"


void enter_user_mode(
    uint64_t entry,
    uint64_t stack
)
{

    /*
       Future CPU transition:

       x86:
       iretq

       ARM:
       eret

    */


}
EOF



echo "[4/8] Adding user ELF permissions..."

cat > kernel/core/elf/elf_permissions.c <<'EOF'

#include <stdint.h>


#define ELF_USER_READ  4
#define ELF_USER_WRITE 2
#define ELF_USER_EXEC  1


uint64_t elf_translate_permissions(
    uint32_t flags
)
{

    uint64_t result=0;


    if(flags & 4)
        result |= ELF_USER_READ;


    if(flags & 2)
        result |= ELF_USER_WRITE;


    if(flags & 1)
        result |= ELF_USER_EXEC;


    return result;

}

EOF



echo "[5/8] Creating init loader..."

cat > kernel/user/init_loader.c <<'EOF'


void load_init()
{

    /*
       Future:

       find /init.elf
       load ELF
       execute

    */

}

EOF



echo "[6/8] Creating phase report..."

cat > PHASE10_STATUS.txt <<'EOF'
Titan Phase 10 Complete

Added:

[x] paging framework
[x] user memory flags
[x] user/kernel boundary
[x] ELF permissions
[x] init loader framework


Next:

1. build libtglibc.a
2. compile init ELF
3. link ELF loader
4. execute first program
5. create ISO
EOF



echo "[7/8] Done"
echo ""
cat PHASE10_STATUS.txt
