#ifndef TITAN_PROCESS_ABI_H
#define TITAN_PROCESS_ABI_H


#include <stdint.h>


#define TITAN_PROCESS_VERSION 1


typedef uint64_t titan_pid_t;


typedef struct
{
    titan_pid_t pid;

    titan_pid_t parent;

    uint64_t state;

    uint64_t entry;

} titan_process_info_t;


#endif
