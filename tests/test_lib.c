/* SPDX-License-Identifier: MIT */
#include "io.h"
#include "test.h"

int test_lib(void)
{
    char buffer[128];
    unsigned char memory[8];

    (void)memset(memory, 0xab, sizeof(memory));
    for (size_t index = 0; index < sizeof(memory); ++index) {
        TEST_ASSERT(memory[index] == 0xab);
    }
    memcpy(memory, "hello", 5);
    TEST_ASSERT(memory[0] == 'h' && memory[4] == 'o');
    TEST_ASSERT(strlen("hello") == 5);
    TEST_ASSERT(strcmp("abc", "abc") == 0);
    TEST_ASSERT(strcmp("abc", "abd") < 0);
    TEST_ASSERT(strncmp("abcdef", "abcxyz", 3) == 0);

    (void)ksnprintf(buffer, sizeof(buffer), "%d %x %s %c %%", -42, 0x2a,
                    "ok", 'Z');
    TEST_ASSERT_STR_EQ(buffer, "-42 2a ok Z %");
    (void)ksnprintf(buffer, 4, "abcdef");
    TEST_ASSERT(strlen(buffer) == 3);
    return 0;
}
