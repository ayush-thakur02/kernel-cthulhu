/* SPDX-License-Identifier: MIT */
#include "idt.h"

#include "io.h"

static uint64_t ticks;

void pit_init(uint32_t frequency)
{
    uint32_t divisor = 1193182u / frequency;
    outb(0x43, 0x36);
    outb(0x40, (uint8_t)(divisor & 0xff));
    outb(0x40, (uint8_t)((divisor >> 8) & 0xff));
}

void pit_on_tick(void)
{
    ++ticks;
}

uint64_t timer_ticks(void)
{
    return ticks;
}
