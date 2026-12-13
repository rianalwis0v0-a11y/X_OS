#ifndef TITAN_FILESYSTEM_ABI_H
#define TITAN_FILESYSTEM_ABI_H


#include <stdint.h>


#define TITAN_FILESYSTEM_VERSION 1



typedef uint64_t titan_fd_t;



typedef struct
{
    uint64_t size;

    uint64_t flags;

    uint64_t created;

    uint64_t modified;

} titan_file_info_t;



#define TITAN_FILE_READ   0x01
#define TITAN_FILE_WRITE  0x02
#define TITAN_FILE_CREATE 0x04



#endif
