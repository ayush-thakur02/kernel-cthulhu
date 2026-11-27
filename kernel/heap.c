/* SPDX-License-Identifier: MIT */
#include "memory.h"

#include <stddef.h>
#include <stdint.h>

#define HEAP_SIZE (1024u * 1024u)
#define HEAP_ALIGNMENT 16u

typedef struct HeapBlock {
    size_t size;
    int used;
    struct HeapBlock *next;
} __attribute__((aligned(HEAP_ALIGNMENT))) HeapBlock;

static uint8_t heap_storage[HEAP_SIZE] __attribute__((aligned(HEAP_ALIGNMENT)));
static HeapBlock *heap_first;

void heap_init(void)
{
    heap_first = (HeapBlock *)heap_storage;
    heap_first->size = HEAP_SIZE - sizeof(HeapBlock);
    heap_first->used = 0;
    heap_first->next = NULL;
}

void *kmalloc(size_t size)
{
    if (size == 0 || heap_first == NULL) {
        return NULL;
    }
    size = (size + HEAP_ALIGNMENT - 1u) & ~(HEAP_ALIGNMENT - 1u);
    HeapBlock *block = heap_first;
    while (block != NULL) {
        if (!block->used && block->size >= size) {
            if (block->size >= size + sizeof(HeapBlock) + HEAP_ALIGNMENT) {
                HeapBlock *next =
                    (HeapBlock *)((uint8_t *)(block + 1) + size);
                next->size = block->size - size - sizeof(HeapBlock);
                next->used = 0;
                next->next = block->next;
                block->next = next;
                block->size = size;
            }
            block->used = 1;
            return block + 1;
        }
        block = block->next;
    }
    return NULL;
}

void kfree(void *pointer)
{
    if (pointer == NULL) {
        return;
    }
    HeapBlock *block = (HeapBlock *)pointer - 1;
    block->used = 0;
    HeapBlock *current = heap_first;
    while (current != NULL && current->next != NULL) {
        if (!current->used && !current->next->used) {
            current->size += sizeof(HeapBlock) + current->next->size;
            current->next = current->next->next;
        } else {
            current = current->next;
        }
    }
}

size_t heap_used(void)
{
    size_t used = 0;
    for (HeapBlock *block = heap_first; block != NULL; block = block->next) {
        if (block->used) {
            used += block->size;
        }
    }
    return used;
}
