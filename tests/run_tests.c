/* SPDX-License-Identifier: MIT */
#include <stdio.h>

#include "test.h"

int test_pmm(void);
int test_lib(void);
int test_ring(void);

int main(void)
{
    int failures = 0;
    RUN_TEST(test_pmm);
    RUN_TEST(test_lib);
    RUN_TEST(test_ring);
    (void)printf("%d failure(s)\n", failures);
    return failures == 0 ? 0 : 1;
}
