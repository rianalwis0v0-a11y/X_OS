#!/bin/bash

BASE="kernel/core"

echo "[Titan] Creating ELF/XEX loader architecture..."

mkdir -p $BASE/elf
mkdir -p $BASE/xex
mkdir -p kernel/process
mkdir -p kernel/memory


# ---------------- ELF ----------------

cat > $BASE/elf/elf_permissions.h <<'EOF'
#ifndef TITAN_ELF_PERMISSIONS_H
#define TITAN_ELF_PERMISSIONS_H

#include <stdint.h>

int elf_check_permissions(uint32_t flags);

#endif
EOF


cat > $BASE/elf/elf_permissions.c <<'EOF'
#include "elf_permissions.h"

int elf_check_permissions(uint32_t flags)
{
    return 0;
}
EOF



cat > $BASE/elf/elf_segment.h <<'EOF'
#ifndef TITAN_ELF_SEGMENT_H
#define TITAN_ELF_SEGMENT_H

#include <stdint.h>

typedef struct
{
    uint64_t address;
    uint64_t size;
    uint32_t flags;
    uint32_t type;

} elf_segment_t;


#endif
EOF



cat > $BASE/elf/elf_context.h <<'EOF'
#ifndef TITAN_ELF_CONTEXT_H
#define TITAN_ELF_CONTEXT_H

#include <stdint.h>

typedef struct
{
    uint64_t entry;
    uint64_t segment_count;
    uint64_t process_id;

} elf_context_t;


#endif
EOF


cat > $BASE/elf/elf_context.c <<'EOF'
#include "elf_context.h"
EOF



cat > $BASE/elf/elf_reader.h <<'EOF'
#ifndef TITAN_ELF_READER_H
#define TITAN_ELF_READER_H

int elf_read_header(void* file);

#endif
EOF


cat > $BASE/elf/elf_reader.c <<'EOF'
#include "elf_reader.h"

int elf_read_header(void* file)
{
    return 0;
}
EOF



cat > $BASE/elf/elf_error.h <<'EOF'
#ifndef TITAN_ELF_ERROR_H
#define TITAN_ELF_ERROR_H

#define ELF_OK 0
#define ELF_BAD_MAGIC -1
#define ELF_BAD_ARCH -2
#define ELF_NO_MEMORY -3
#define ELF_INVALID_ENTRY -4

#endif
EOF



cat > $BASE/elf/elf_exec.h <<'EOF'
#ifndef TITAN_ELF_EXEC_H
#define TITAN_ELF_EXEC_H

int elf_start(void* image);

#endif
EOF


cat > $BASE/elf/elf_exec.c <<'EOF'
#include "elf_exec.h"

int elf_start(void* image)
{
    return 0;
}
EOF



# ---------------- XEX ----------------


cat > $BASE/xex/xex_format.h <<'EOF'
#ifndef TITAN_XEX_FORMAT_H
#define TITAN_XEX_FORMAT_H

#include <stdint.h>


#define XEX_MAGIC 0x58455831


typedef struct
{
    uint32_t magic;
    uint32_t version;

    uint64_t entry;

    uint32_t segments;

} xex_header_t;


#endif
EOF



cat > $BASE/xex/xex.h <<'EOF'
#ifndef TITAN_XEX_H
#define TITAN_XEX_H

int xex_load(void* file);

#endif
EOF



cat > $BASE/xex/xex.c <<'EOF'
#include "xex.h"

int xex_load(void* file)
{
    return 0;
}
EOF



cat > $BASE/xex/xex_loader.c <<'EOF'
#include "xex.h"

int xex_execute(void* file)
{
    return xex_load(file);
}
EOF



# ---------------- Process ----------------


cat > kernel/process/address_space.h <<'EOF'
#ifndef TITAN_ADDRESS_SPACE_H
#define TITAN_ADDRESS_SPACE_H

typedef struct
{
    void* page_table;

} address_space_t;


#endif
EOF



cat > kernel/process/stack.h <<'EOF'
#ifndef TITAN_STACK_H
#define TITAN_STACK_H

void* stack_create();

#endif
EOF



cat > kernel/process/stack.c <<'EOF'
#include "stack.h"

void* stack_create()
{
    return 0;
}
EOF



# ---------------- Memory ----------------


cat > kernel/memory/paging.h <<'EOF'
#ifndef TITAN_PAGING_H
#define TITAN_PAGING_H

void paging_init();

#endif
EOF



cat > kernel/memory/paging.c <<'EOF'
#include "paging.h"

void paging_init()
{

}
EOF



echo ""
echo "[Titan] Loader architecture created!"
echo ""
echo "Created:"
find kernel/core/elf kernel/core/xex -type f
