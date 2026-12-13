#ifndef TITAN_SCHEDULER_H
#define TITAN_SCHEDULER_H


#include <stdint.h>
#include "../process/process.h"



void scheduler_init();


void scheduler_run();


titan_process_t*
scheduler_current();


uint64_t scheduler_entry();



#endif
