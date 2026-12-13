#include "../../abi/tabi.h"
#include "../../abi/syscalls.h"
#include "../../update/update.h"


/*
    Titan syscall dispatcher

    ABI router:
    syscall ID -> kernel subsystem
*/


/* Core */
long sys_xget_version(void);

long sys_xwrite(long handle, long buffer, long size);
long sys_xread(long handle, long buffer, long size);


/* Filesystem */

long sys_xopen(long path, long flags, long unused);
long sys_xclose(long fd);

long sys_xreadfile(
    long fd,
    long buffer,
    long size
);

long sys_xwritefile(
    long fd,
    long buffer,
    long size
);


/* Memory */

void* sys_xalloc(long size);
void sys_xfree(long address);


/* Process */

long sys_xfork(void);

long sys_xwait(
    long pid
);

long sys_xgetpid(void);

long sys_xsleep(
    long ticks
);

long sys_xexec(
    long path,
    long args,
    long env
);

long sys_xexit(
    long code
);



long titan_syscall_dispatch(
    long id,
    long arg1,
    long arg2,
    long arg3
)
{

    switch(id)
    {

        /*
            CORE
        */

        case XWRITE:
            return sys_xwrite(
                arg1,
                arg2,
                arg3
            );


        case XREAD:
            return sys_xread(
                arg1,
                arg2,
                arg3
            );


        case XGET_VERSION:
            return sys_xget_version();



        /*
            MEMORY
        */

        case XALLOC:
            return (long)
                sys_xalloc(arg1);


        case XFREE:
            sys_xfree(arg1);

            return X_SUCCESS;



        /*
            FILESYSTEM
        */

        case XOPEN:
            return sys_xopen(
                arg1,
                arg2,
                arg3
            );


        case XCLOSE:
            return sys_xclose(
                arg1
            );


        case XREADFILE:
            return sys_xreadfile(
                arg1,
                arg2,
                arg3
            );


        case XWRITEFILE:
            return sys_xwritefile(
                arg1,
                arg2,
                arg3
            );



        /*
            PROCESS
        */

        case XFORK:
            return sys_xfork();


        case XWAIT:
            return sys_xwait(
                arg1
            );


        case XGETPID:
            return sys_xgetpid();


        case XSLEEP:
            return sys_xsleep(
                arg1
            );


        case XEXEC:
            return sys_xexec(
                arg1,
                arg2,
                arg3
            );


        case XEXIT:
            return sys_xexit(
                arg1
            );



        /*
            UPDATE SYSTEM
        */

        case XUPDATE_CHECK:
            return update_check();


        case XUPDATE_BEGIN:
            return update_begin();


        case XUPDATE_WRITE:
            return update_write(
                (const void*)arg1,
                (uint64_t)arg2
            );


        case XUPDATE_VERIFY:
            return update_verify();


        case XUPDATE_COMMIT:
            return update_commit();


        case XUPDATE_ROLLBACK:
            return update_rollback();


        case XUPDATE_STATUS:
            return update_status(
                (titan_update_t*)arg1
            );



        default:
            return X_NOT_SUPPORTED;
    }
}
