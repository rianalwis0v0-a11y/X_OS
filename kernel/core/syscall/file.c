#include "../../abi/tabi.h"
#include "../../abi/syscalls.h"

#include "../../fs/xfs.h"


long sys_xopen(
    long path,
    long flags,
    long unused
)
{
    (void)flags;
    (void)unused;


    return xfs_open(
        (const char*)path
    );
}



long sys_xclose(
    long fd
)
{
    xfs_close(
        (int)fd
    );


    return X_SUCCESS;
}



long sys_xreadfile(
    long fd,
    long buffer,
    long size
)
{
    return xfs_read(
        (int)fd,
        (void*)buffer,
        (uint64_t)size
    );
}



long sys_xwritefile(
    long fd,
    long buffer,
    long size
)
{
    return xfs_write(
        (int)fd,
        (const void*)buffer,
        (uint64_t)size
    );
}
