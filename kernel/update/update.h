#ifndef TITAN_UPDATE_H
#define TITAN_UPDATE_H

#include <stdint.h>

#define TITAN_UPDATE_VERSION 1

#define UPDATE_IDLE        0
#define UPDATE_RUNNING     1
#define UPDATE_READY       2
#define UPDATE_FAILED      3

typedef struct
{
    uint32_t version;
    uint32_t state;
    uint64_t size;
    char package_name[64];
} titan_update_t;

void update_init(void);

int update_check(void);

int update_begin(void);

int update_write(
    const void *data,
    uint64_t size
);

int update_verify(void);

int update_commit(void);

int update_rollback(void);

int update_status(
    titan_update_t *status
);

#endif
