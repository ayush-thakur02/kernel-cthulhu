/* SPDX-License-Identifier: MIT */
#include "io.h"

void panic(const char *message)
{
    kprintf("PANIC: %s\n", message);
    for (;;) {
        __asm__ volatile("cli; hlt");
    }
}
