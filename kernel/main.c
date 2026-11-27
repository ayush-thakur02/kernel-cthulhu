/* SPDX-License-Identifier: MIT */
#include "idt.h"
#include "io.h"
#include "memory.h"
#include "sched.h"

#include <stdint.h>

extern void shell_run(void);

static void demo_thread(void)
{
    volatile uint64_t counter = 0;
    for (;;) {
        ++counter;
        if ((counter % 5000000u) == 0) {
            kprintf("[demo-a] alive counter=%u\n", (unsigned)(counter / 5000000u));
        }
        sched_yield();
    }
}

static void demo_thread_b(void)
{
    volatile uint64_t counter = 0;
    for (;;) {
        ++counter;
        if ((counter % 7000000u) == 0) {
            kprintf("[demo-b] alive counter=%u\n", (unsigned)(counter / 7000000u));
        }
        sched_yield();
    }
}

void kernel_main(uint32_t multiboot_address)
{
    uint32_t memory_upper_kb = 128u * 1024u;
    if (multiboot_address != 0) {
        uint32_t flags = *(const uint32_t *)(uintptr_t)multiboot_address;
        if ((flags & (1u << 0)) != 0) {
            memory_upper_kb =
                *(const uint32_t *)(uintptr_t)(multiboot_address + 8u);
        }
    }
    serial_init();
    vga_init();
    kprintf("\nkernel-cthulhu booting\n");
    pmm_init(memory_upper_kb);
    heap_init();
    gdt_init();
    idt_init();
    pic_remap();
    pit_init(100);
    keyboard_init();
    kprintf("memory: total=%u used=%u free=%u frames\n",
            (unsigned)pmm_total_frames(), (unsigned)pmm_used_frames(),
            (unsigned)pmm_free_frames());
    sched_init();
    (void)sched_spawn(demo_thread, "demo-a");
    (void)sched_spawn(demo_thread_b, "demo-b");
    __asm__ volatile("sti");
    kprintf("kernel ready; type help\n");
    shell_run();
    idle_loop();
}
