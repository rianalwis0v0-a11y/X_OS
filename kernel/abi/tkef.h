#ifndef TITAN_TKEF_ABI_H
#define TITAN_TKEF_ABI_H
#include "tabi.h"
#define TKEF_ABI_MAJOR 1u
#define TKEF_ABI_MINOR 0u
#define TKEF_NAME_MAX 48u
#define TKEF_MAX_EXTENSIONS 32u
#define TKEF_MAX_EXPORTS 128u
#define TKEF_MAX_SERVICES 64u
#define TKEF_CAP_EXPORT_REGISTER  (1ULL << 0)
#define TKEF_CAP_EXPORT_LOOKUP    (1ULL << 1)
#define TKEF_CAP_SERVICE_REGISTER (1ULL << 2)
#define TKEF_CAP_SERVICE_CALL     (1ULL << 3)
#define TKEF_CAP_DRIVER_REGISTER  (1ULL << 4)
#define TKEF_CAP_ALL              ((1ULL << 5) - 1ULL)
#define TKEF_EXPORT_PUBLIC 0x0001u
typedef u64 tkef_handle_t;
typedef int (*tkef_extension_start_fn)(void);
typedef void (*tkef_extension_stop_fn)(void);
typedef i64 (*tkef_service_fn)(u64, u64, u64);
typedef struct tkef_extension_descriptor {
    u32 struct_size;
    u16 abi_major;
    u16 abi_minor;
    const char *name;
    u32 version;
    u32 reserved;
    u64 requested_capabilities;
    tkef_extension_start_fn start;
    tkef_extension_stop_fn stop;
} tkef_extension_descriptor_t;
typedef struct tkef_export_ref {
    tkef_handle_t owner;
    void *address;
    u32 version;
    u32 reserved;
} tkef_export_ref_t;
/* Descriptors and callbacks must reside in trusted, already-loaded kernel memory.
   This ABI does not itself load arbitrary object files. */
#endif
