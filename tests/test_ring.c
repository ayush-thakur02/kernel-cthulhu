/* SPDX-License-Identifier: MIT */
#include "memory.h"
#include "test.h"

int test_ring(void)
{
    char buffer[4];
    RingBuffer ring;
    char value;

    ring_init(&ring, buffer, sizeof(buffer));
    TEST_ASSERT(ring_push(&ring, 'a') == 0);
    TEST_ASSERT(ring_push(&ring, 'b') == 0);
    TEST_ASSERT(ring_push(&ring, 'c') == 0);
    TEST_ASSERT(ring_push(&ring, 'd') == 0);
    TEST_ASSERT(ring_push(&ring, 'e') != 0);
    TEST_ASSERT(ring_pop(&ring, &value) == 0 && value == 'a');
    TEST_ASSERT(ring_push(&ring, 'e') == 0);
    TEST_ASSERT(ring_pop(&ring, &value) == 0 && value == 'b');
    TEST_ASSERT(ring_pop(&ring, &value) == 0 && value == 'c');
    TEST_ASSERT(ring_pop(&ring, &value) == 0 && value == 'd');
    TEST_ASSERT(ring_pop(&ring, &value) == 0 && value == 'e');
    TEST_ASSERT(ring_pop(&ring, &value) != 0);

    ring_init(&ring, buffer, 0);
    TEST_ASSERT(ring_push(&ring, 'x') != 0);
    TEST_ASSERT(ring_pop(&ring, &value) != 0);
    return 0;
}
