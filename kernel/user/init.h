#ifndef TITAN_INIT_H
#define TITAN_INIT_H

#include <stdint.h>

extern uint8_t init_program[];
extern uint64_t init_program_size;

void init_start(void);

#endif
