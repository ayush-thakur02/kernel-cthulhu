/* SPDX-License-Identifier: MIT */
#include <stdint.h>

#include "memory.h"
#include "test.h"

int test_pmm(void)
{
    pmm_reset(64, 8);
    TEST_ASSERT(pmm_total_frames() == 64);
    TEST_ASSERT(pmm_used_frames() == 8);
    TEST_ASSERT(pmm_free_frames() == 56);
    uint64_t frame = pmm_alloc_frame();
    TEST_ASSERT(frame == 8u * 4096u);
    TEST_ASSERT(pmm_used_frames() == 9);
    TEST_ASSERT(pmm_free_frame(frame) == 0);
    TEST_ASSERT(pmm_used_frames() == 8);
    TEST_ASSERT(pmm_free_frame(frame) != 0);
    TEST_ASSERT(pmm_free_frame(0) != 0);
    uint64_t next = pmm_alloc_frame();
    TEST_ASSERT(next == frame);
    return 0;
}
