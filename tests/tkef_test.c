#include "../kernel/core/extensions/tkef.h"
#include <stdio.h>

static int starts;
static int stops;

static int provider_start(void) { ++starts; return X_SUCCESS; }
static void provider_stop(void) { ++stops; }
static i64 add_service(u64 a, u64 b, u64 c) { return (i64)(a + b + c); }
static int exported_function(void) { return 42; }

#define CHECK(x) do { if (!(x)) { printf("FAIL: %s:%d: %s\n", __FILE__, __LINE__, #x); return 1; } } while (0)

int main(void)
{
    tkef_handle_t provider = 0, consumer = 0, restricted = 0;
    tkef_export_ref_t ref;
    i64 result = 0;
    tkef_extension_descriptor_t p = {
        sizeof(tkef_extension_descriptor_t), TKEF_ABI_MAJOR, TKEF_ABI_MINOR,
        "test.provider", 1, 0,
        TKEF_CAP_EXPORT_REGISTER | TKEF_CAP_SERVICE_REGISTER,
        provider_start, provider_stop
    };
    tkef_extension_descriptor_t c = {
        sizeof(tkef_extension_descriptor_t), TKEF_ABI_MAJOR, TKEF_ABI_MINOR,
        "test.consumer", 1, 0,
        TKEF_CAP_EXPORT_LOOKUP | TKEF_CAP_SERVICE_CALL,
        0, 0
    };
    tkef_extension_descriptor_t r = {
        sizeof(tkef_extension_descriptor_t), TKEF_ABI_MAJOR, TKEF_ABI_MINOR,
        "test.restricted", 1, 0, 0, 0, 0
    };

    CHECK(tkef_init() == X_SUCCESS);
    CHECK(tkef_register_extension(&p, &provider) == X_SUCCESS);
    CHECK(starts == 1 && provider != 0);
    CHECK(tkef_register_extension(&p, &restricted) == X_ALREADY_EXISTS);
    CHECK(tkef_register_extension(&c, &consumer) == X_SUCCESS);
    CHECK(tkef_register_extension(&r, &restricted) == X_SUCCESS);

    CHECK(tkef_register_export(provider, "test.answer", (void *)&exported_function, 1, TKEF_EXPORT_PUBLIC) == X_SUCCESS);
    CHECK(tkef_register_export(provider, "test.answer", (void *)&exported_function, 1, 0) == X_ALREADY_EXISTS);
    CHECK(tkef_register_export(restricted, "test.denied", (void *)&exported_function, 1, 0) == X_ACCESS_DENIED);
    CHECK(tkef_export_acquire(consumer, "test.answer", 1, &ref) == X_SUCCESS);
    CHECK(ref.address == (void *)&exported_function && ref.version == 1);
    CHECK(tkef_unregister_extension(provider) == X_ERROR);
    tkef_export_release(&ref);
    CHECK(ref.owner == 0 && ref.address == 0);

    CHECK(tkef_register_service(provider, "test.add", add_service) == X_SUCCESS);
    CHECK(tkef_call_service(consumer, "test.add", 10, 20, 12, &result) == X_SUCCESS);
    CHECK(result == 42);
    CHECK(tkef_call_service(restricted, "test.add", 1, 2, 3, &result) == X_ACCESS_DENIED);

    CHECK(tkef_unregister_extension(provider) == X_SUCCESS);
    CHECK(stops == 1);
    CHECK(tkef_export_acquire(consumer, "test.answer", 1, &ref) == X_NOT_FOUND);
    CHECK(tkef_unregister_extension(consumer) == X_SUCCESS);
    CHECK(tkef_unregister_extension(restricted) == X_SUCCESS);

    puts("TKEF tests passed");
    return 0;
}
