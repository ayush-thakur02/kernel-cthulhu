/* SPDX-License-Identifier: MIT */
#ifndef KERNEL_CTHULHU_MEMORY_H
#define KERNEL_CTHULHU_MEMORY_H

#include <stddef.h>
#include <stdint.h>

void pmm_init(uint32_t memory_upper_kb);
void pmm_reset(size_t total_frames, size_t used_frames);
uint64_t pmm_alloc_frame(void);
int pmm_free_frame(uint64_t frame);
size_t pmm_total_frames(void);
size_t pmm_used_frames(void);
size_t pmm_free_frames(void);

void heap_init(void);
void *kmalloc(size_t size);
void kfree(void *pointer);
size_t heap_used(void);

typedef struct {
    char *buffer;
    size_t capacity;
    size_t head;
    size_t tail;
    size_t count;
} RingBuffer;

void ring_init(RingBuffer *ring, char *buffer, size_t capacity);
int ring_push(RingBuffer *ring, char value);
int ring_pop(RingBuffer *ring, char *value);

#endif /* KERNEL_CTHULHU_MEMORY_H */
