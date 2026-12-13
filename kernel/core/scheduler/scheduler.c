#include "scheduler.h"


static titan_process_t* current_process = 0;



void scheduler_init()
{
    current_process = 0;
}



void scheduler_run()
{

    /*
        Simple round-robin foundation.

        Finds the first READY process
        and switches it to RUNNING.
    */


    for(int i = 0; i < MAX_PROCESSES; i++)
    {

        titan_process_t* p =
            process_get(i);



        if(p == 0)
            continue;



        if(p->state == PROCESS_READY)
        {

            current_process = p;


            current_process->state =
                PROCESS_RUNNING;


            return;

        }

    }

}



titan_process_t*
scheduler_current()
{
    return current_process;
}



uint64_t scheduler_entry()
{

    if(current_process == 0)
        return 0;


    return current_process->entry;

}
