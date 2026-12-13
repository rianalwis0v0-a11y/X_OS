#include "../../abi/tabi.h"

#include <stdint.h>


extern void terminal_write(
    const char* buffer,
    uint64_t length
);



long sys_write(
    int fd,
    const char* buffer,
    uint64_t size
)
{
    if(fd != 1)
        return -1;


    terminal_write(
        buffer,
        size
    );


    return size;
}

