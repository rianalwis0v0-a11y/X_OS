#ifndef TITAN_HAL_H
#define TITAN_HAL_H
#include "../../abi/tabi.h"

/* Titan HAL provider ABI v1. Interface contract only; no runtime registry or
 * hardware backend is implemented by this header.
 */
#define TITAN_HAL_ABI_MAJOR 1u
#define TITAN_HAL_ABI_MINOR 0u
#define TITAN_HAL_NAME_MAX 48u
#define TITAN_HAL_CAP_TIMER       (1ULL << 0)
#define TITAN_HAL_CAP_INTERRUPT   (1ULL << 1)
#define TITAN_HAL_CAP_PHYS_MEMORY (1ULL << 2)
#define TITAN_HAL_CAP_PORT_IO     (1ULL << 3)
#define TITAN_HAL_CAP_MMIO        (1ULL << 4)
#define TITAN_HAL_CAP_CONSOLE     (1ULL << 5)

typedef struct titan_hal_timer_ops {
    u32 struct_size;
    int (*initialize)(void);
    u64 (*read_counter)(void);
    u64 (*frequency_hz)(void);
    int (*set_oneshot)(u64 ticks);
} titan_hal_timer_ops_t;

typedef struct titan_hal_interrupt_ops {
    u32 struct_size;
    int (*initialize)(void);
    int (*register_handler)(u32 vector, void (*handler)(void *), void *context);
    int (*mask)(u32 irq);
    int (*unmask)(u32 irq);
    void (*end_of_interrupt)(u32 vector);
} titan_hal_interrupt_ops_t;

typedef struct titan_hal_memory_ops {
    u32 struct_size;
    int (*map_mmio)(u64 physical, u64 virtual_address, u64 length, u64 flags);
    int (*unmap_mmio)(u64 virtual_address, u64 length);
} titan_hal_memory_ops_t;

typedef struct titan_hal_io_ops {
    u32 struct_size;
    u8 (*read8)(u16 port);
    u16 (*read16)(u16 port);
    u32 (*read32)(u16 port);
    void (*write8)(u16 port, u8 value);
    void (*write16)(u16 port, u16 value);
    void (*write32)(u16 port, u32 value);
} titan_hal_io_ops_t;

typedef struct titan_hal_platform_descriptor {
    u32 struct_size;
    u16 abi_major;
    u16 abi_minor;
    const char *name;
    u32 version;
    u32 reserved;
    u64 capabilities;
    const titan_hal_timer_ops_t *timer;
    const titan_hal_interrupt_ops_t *interrupts;
    const titan_hal_memory_ops_t *memory;
    const titan_hal_io_ops_t *io;
} titan_hal_platform_descriptor_t;

/* Future registry requirements:
 * - Trusted resident kernel code only.
 * - Validate descriptor sizes, ABI, capabilities and required callbacks.
 * - Keep operation tables alive until provider removal completes.
 * - Refuse removal while callbacks are in flight.
 * - Select the platform during boot; hot replacement requires quiescence.
 */
#endif
