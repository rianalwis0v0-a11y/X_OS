#include "process.h"


static titan_process_t process_table[MAX_PROCESSES];


static uint64_t next_pid = 1;



void process_init(void)
{
    for(int i = 0; i < MAX_PROCESSES; i++)
    {
        process_table[i].pid = 0;
        process_table[i].state = PROCESS_EMPTY;
    }
}



titan_process_t* process_create(
    uint64_t entry
)
{
    for(int i = 0; i < MAX_PROCESSES; i++)
    {
        if(process_table[i].state == PROCESS_EMPTY)
        {
            titan_process_t *p =
                &process_table[i];


            p->pid = next_pid++;

            p->entry = entry;

            p->stack = 0;

            p->address_space = 0;

            p->parent = 0;

            p->exit_code = 0;

            p->state =
                PROCESS_READY;


            return p;
        }
    }


    return 0;
}



void process_destroy(
    titan_process_t *process
)
{
    if(!process)
        return;


    process->state =
        PROCESS_EMPTY;


    process->pid = 0;
}



titan_process_t* process_get(
    uint64_t pid
)
{
    for(int i = 0; i < MAX_PROCESSES; i++)
    {
        if(process_table[i].pid == pid)
            return &process_table[i];
    }


    return 0;
}



titan_process_t* process_next(void)
{
    for(int i = 0; i < MAX_PROCESSES; i++)
    {
        if(process_table[i].state == PROCESS_READY)
            return &process_table[i];
    }


    return 0;
}
