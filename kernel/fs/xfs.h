#ifndef TITAN_XFS_H
#define TITAN_XFS_H

#include <stdint.h>

#define XFS_MAX_FILES 64
#define XFS_NAME_MAX 64
#define XFS_DATA_SIZE 4096


typedef struct
{
    uint8_t used;

    char name[XFS_NAME_MAX];

    uint8_t data[XFS_DATA_SIZE];

    uint64_t size;

} xfs_file_t;



void xfs_init(void);


int xfs_create(
    const char *name
);


int xfs_open(
    const char *name
);


long xfs_read(
    int fd,
    void *buffer,
    uint64_t size
);


long xfs_write(
    int fd,
    const void *buffer,
    uint64_t size
);


void xfs_close(
    int fd
);


#endif
