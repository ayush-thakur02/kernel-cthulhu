/* SPDX-License-Identifier: MIT */
#ifndef KERNEL_CTHULHU_IDT_H
#define KERNEL_CTHULHU_IDT_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint64_t r15;
    uint64_t r14;
    uint64_t r13;
    uint64_t r12;
    uint64_t r11;
    uint64_t r10;
    uint64_t r9;
    uint64_t r8;
    uint64_t rbp;
    uint64_t rdi;
    uint64_t rsi;
    uint64_t rdx;
    uint64_t rcx;
    uint64_t rbx;
    uint64_t rax;
    uint64_t vector;
    uint64_t error;
} Registers;

void gdt_init(void);
void idt_init(void);
void pic_remap(void);
void pit_init(uint32_t frequency);
void pit_on_tick(void);
void keyboard_init(void);
void keyboard_on_scancode(uint8_t scancode);
uint64_t timer_ticks(void);
int keyboard_getchar(char *character);
void isr_handler(Registers *registers);
void idle_loop(void);

#endif /* KERNEL_CTHULHU_IDT_H */
