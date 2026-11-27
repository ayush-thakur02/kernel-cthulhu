/* SPDX-License-Identifier: MIT */
#include "memory.h"

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define PMM_MAX_FRAMES 32768u
#define PMM_FRAME_SIZE 4096u

static uint8_t bitmap[PMM_MAX_FRAMES / 8u];
static size_t total_frames;
static size_t used_frames;
static size_t reserved_frames;

static int frame_is_used(size_t frame)
{
    return (bitmap[frame / 8u] & (uint8_t)(1u << (frame % 8u))) != 0;
}

static void frame_set(size_t frame)
{
    bitmap[frame / 8u] |= (uint8_t)(1u << (frame % 8u));
}

static void frame_clear(size_t frame)
{
    bitmap[frame / 8u] &= (uint8_t)~(1u << (frame % 8u));
}

void pmm_reset(size_t frames, size_t used)
{
    total_frames = frames > PMM_MAX_FRAMES ? PMM_MAX_FRAMES : frames;
    reserved_frames = used > total_frames ? total_frames : used;
    used_frames = reserved_frames;
    memset(bitmap, 0, sizeof(bitmap));
    for (size_t frame = 0; frame < reserved_frames; ++frame) {
        frame_set(frame);
    }
}

#ifndef HOST_TEST
extern uint8_t kernel_end;

void pmm_init(uint32_t memory_upper_kb)
{
    uint64_t bytes = (uint64_t)memory_upper_kb * 1024u + 0x100000u;
    size_t frames = (size_t)(bytes / PMM_FRAME_SIZE);
    uintptr_t kernel = (uintptr_t)&kernel_end;
    size_t reserved = (size_t)((kernel + PMM_FRAME_SIZE - 1u) / PMM_FRAME_SIZE);
    pmm_reset(frames, reserved);
}
#endif

uint64_t pmm_alloc_frame(void)
{
    for (size_t frame = reserved_frames; frame < total_frames; ++frame) {
        if (!frame_is_used(frame)) {
            frame_set(frame);
            ++used_frames;
            return (uint64_t)frame * PMM_FRAME_SIZE;
        }
    }
    return 0;
}

int pmm_free_frame(uint64_t address)
{
    size_t frame = (size_t)(address / PMM_FRAME_SIZE);
    if (address % PMM_FRAME_SIZE != 0 || frame < reserved_frames ||
        frame >= total_frames || !frame_is_used(frame)) {
        return -1;
    }
    frame_clear(frame);
    --used_frames;
    return 0;
}

size_t pmm_total_frames(void)
{
    return total_frames;
}

size_t pmm_used_frames(void)
{
    return used_frames;
}

size_t pmm_free_frames(void)
{
    return total_frames - used_frames;
}

void ring_init(RingBuffer *ring, char *buffer, size_t capacity)
{
    ring->buffer = buffer;
    ring->capacity = capacity;
    ring->head = 0;
    ring->tail = 0;
    ring->count = 0;
}

int ring_push(RingBuffer *ring, char value)
{
    if (ring->capacity == 0 || ring->count == ring->capacity) {
        return -1;
    }
    ring->buffer[ring->head] = value;
    ring->head = (ring->head + 1u) % ring->capacity;
    ++ring->count;
    return 0;
}

int ring_pop(RingBuffer *ring, char *value)
{
    if (ring->capacity == 0 || ring->count == 0) {
        return -1;
    }
    *value = ring->buffer[ring->tail];
    ring->tail = (ring->tail + 1u) % ring->capacity;
    --ring->count;
    return 0;
}
