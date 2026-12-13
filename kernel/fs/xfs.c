#include "xfs.h"

#include <string.h>


static xfs_file_t files[XFS_MAX_FILES];


uint8_t xfs_loaded = 0;


void xfs_init(void)
{
    for(int i = 0; i < XFS_MAX_FILES; i++)
    {
        files[i].used = 0;
        files[i].size = 0;
    }

    xfs_loaded = 1;
}



int xfs_create(
    const char *name
)
{
    for(int i = 0; i < XFS_MAX_FILES; i++)
    {
        if(!files[i].used)
        {
            files[i].used = 1;

            strncpy(
                files[i].name,
                name,
                XFS_NAME_MAX - 1
            );

            files[i].name[XFS_NAME_MAX-1] = 0;

            files[i].size = 0;

            return i;
        }
    }


    return -1;
}



int xfs_open(
    const char *name
)
{
    for(int i = 0; i < XFS_MAX_FILES; i++)
    {
        if(files[i].used &&
           strcmp(files[i].name,name)==0)
        {
            return i;
        }
    }


    return -1;
}



long xfs_read(
    int fd,
    void *buffer,
    uint64_t size
)
{
    if(fd < 0 || fd >= XFS_MAX_FILES)
        return -1;


    if(!files[fd].used)
        return -1;


    if(size > files[fd].size)
        size = files[fd].size;


    memcpy(
        buffer,
        files[fd].data,
        size
    );


    return size;
}



long xfs_write(
    int fd,
    const void *buffer,
    uint64_t size
)
{
    if(fd < 0 || fd >= XFS_MAX_FILES)
        return -1;


    if(!files[fd].used)
        return -1;


    if(size > XFS_DATA_SIZE)
        size = XFS_DATA_SIZE;


    memcpy(
        files[fd].data,
        buffer,
        size
    );


    files[fd].size = size;


    return size;
}



void xfs_close(
    int fd
)
{
    (void)fd;
}
