#ifndef TITAN_PROCESS_H
#define TITAN_PROCESS_H

#include <stdint.h>

#define MAX_PROCESSES 64


#define PROCESS_EMPTY    0
#define PROCESS_READY    1
#define PROCESS_RUNNING  2
#define PROCESS_SLEEPING 3
#define PROCESS_STOPPED  4


typedef struct
{
    uint64_t pid;

    uint64_t entry;

    uint64_t stack;

    uint64_t address_space;

    uint64_t parent;

    int state;

    int exit_code;

} titan_process_t;



void process_init(void);


titan_process_t* process_create(
    uint64_t entry
);


void process_destroy(
    titan_process_t *process
);


titan_process_t* process_get(
    uint64_t pid
);


titan_process_t* process_next(void);


#endif
