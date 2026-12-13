#include "api.h"
#include "../memory/api.h"


titan_api_table_t titan_api =
{
    .version = TITAN_API_VERSION,

    .alloc = titan_alloc,

    .free = titan_release
};
