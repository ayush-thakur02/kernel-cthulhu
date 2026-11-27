/* SPDX-License-Identifier: MIT */
#include "io.h"
#include "memory.h"
#include "idt.h"
#include "sched.h"

#include <stddef.h>
#include <string.h>

static char line[128];
static size_t line_length;

static void prompt(void)
{
    kprintf("mini> ");
}

static void execute(const char *command)
{
    if (strcmp(command, "help") == 0) {
        kprintf("commands: help, echo TEXT, ticks, mem, threads, clear, halt\n");
    } else if (strncmp(command, "echo ", 5) == 0) {
        kprintf("%s\n", command + 5);
    } else if (strcmp(command, "ticks") == 0) {
        kprintf("ticks=%u\n", (unsigned)timer_ticks());
    } else if (strcmp(command, "mem") == 0) {
        kprintf("frames total=%u used=%u free=%u heap=%u\n",
                (unsigned)pmm_total_frames(), (unsigned)pmm_used_frames(),
                (unsigned)pmm_free_frames(), (unsigned)heap_used());
    } else if (strcmp(command, "threads") == 0) {
        sched_print();
    } else if (strcmp(command, "clear") == 0) {
        vga_init();
    } else if (strcmp(command, "halt") == 0) {
        kprintf("halting\n");
        for (;;) {
            __asm__ volatile("cli; hlt");
        }
    } else if (command[0] != '\0') {
        kprintf("unknown command: %s\n", command);
    }
}

void shell_run(void)
{
    char character;
    prompt();
    for (;;) {
        int got = serial_try_read(&character);
        if (!got) {
            got = keyboard_getchar(&character);
        }
        if (!got) {
            sched_yield();
            continue;
        }
        if (character == '\r' || character == '\n') {
            kprintf("\n");
            line[line_length] = '\0';
            execute(line);
            line_length = 0;
            prompt();
        } else if (character == '\b' || character == 127) {
            if (line_length > 0) {
                --line_length;
                kprintf("\b \b");
            }
        } else if (character >= 32 && character < 127 &&
                   line_length + 1u < sizeof(line)) {
            line[line_length++] = character;
            kputc(character);
        }
        sched_yield();
    }
}
