#include "memory.h"
#include "../drivers/serial/serial.h"
#include <stdint.h>

#define KERNEL_HEAP_START 0x200000

typedef struct heap_block
{
    uint64_t size;
    uint8_t free;
    struct heap_block *next;

} heap_block_t;

static heap_block_t *heap_head;
static uint8_t *heap_current;

void memory_init(void)
{
    serial_print("MEMORY INIT START\n");

    /*
        Titan Kernel Heap Allocator

        Current implementation:
          - Free-list allocator.
          - Allocations are reused after kfree().
          - New blocks are created only when no suitable free block exists.
    */

    heap_head = 0;
    heap_current = (uint8_t *)KERNEL_HEAP_START;

    serial_print("MEMORY INIT DONE\n");
}

void *memory_alloc(uint64_t size)
{
    heap_block_t *block = heap_head;

    while (block)
    {
        if (block->free && block->size >= size)
        {
            block->free = 0;
            return (void *)(block + 1);
        }

        block = block->next;
    }

    block = (heap_block_t *)heap_current;

    block->size = size;
    block->free = 0;
    block->next = 0;

    heap_current += sizeof(heap_block_t) + size;

    if (!heap_head)
    {
        heap_head = block;
    }
    else
    {
        heap_block_t *last = heap_head;

        while (last->next)
        {
            last = last->next;
        }

        last->next = block;
    }

    return (void *)(block + 1);
}

void memory_free(void *ptr)
{
    if (!ptr)
    {
        return;
    }

    heap_block_t *block = ((heap_block_t *)ptr) - 1;

    block->free = 1;
}

void *kmalloc(uint64_t size)
{
    return memory_alloc(size);
}

void kfree(void *ptr)
{
    memory_free(ptr);
}
