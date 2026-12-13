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
