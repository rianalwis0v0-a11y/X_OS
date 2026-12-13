#include "update.h"

static titan_update_t current_update;

void update_init(void)
{
    current_update.version = TITAN_UPDATE_VERSION;
    current_update.state = UPDATE_IDLE;
    current_update.size = 0;
    current_update.package_name[0] = '\0';
}

int update_check(void)
{
    return 0;
}

int update_begin(void)
{
    current_update.state = UPDATE_RUNNING;
    current_update.size = 0;
    return 0;
}

int update_write(
    const void *data,
    uint64_t size
)
{
    (void)data;

    current_update.size += size;

    return 0;
}

int update_verify(void)
{
    return 0;
}

int update_commit(void)
{
    current_update.state = UPDATE_READY;
    return 0;
}

int update_rollback(void)
{
    current_update.state = UPDATE_IDLE;
    current_update.size = 0;
    return 0;
}

int update_status(
    titan_update_t *status
)
{
    if(!status)
        return -1;

    *status = current_update;

    return 0;
}
