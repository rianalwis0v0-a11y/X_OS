#ifndef TITAN_CONTEXT_H
#define TITAN_CONTEXT_H


#include <stdint.h>


void titan_context_switch(
    uint64_t entry,
    uint64_t stack
);


#endif
