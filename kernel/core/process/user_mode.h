#ifndef TITAN_USER_MODE_H
#define TITAN_USER_MODE_H

#include <stdint.h>


void enter_user_mode(
    uint64_t entry,
    uint64_t stack
);


#endif
