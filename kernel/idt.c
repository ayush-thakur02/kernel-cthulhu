/* SPDX-License-Identifier: MIT */
#include "idt.h"

#include "io.h"

extern void idt_flush(uint64_t descriptor);

extern void isr0(void);
extern void isr1(void);
extern void isr2(void);
extern void isr3(void);
extern void isr4(void);
extern void isr5(void);
extern void isr6(void);
extern void isr7(void);
extern void isr8(void);
extern void isr9(void);
extern void isr10(void);
extern void isr11(void);
extern void isr12(void);
extern void isr13(void);
extern void isr14(void);
extern void isr15(void);
extern void isr16(void);
extern void isr17(void);
extern void isr18(void);
extern void isr19(void);
extern void isr20(void);
extern void isr21(void);
extern void isr22(void);
extern void isr23(void);
extern void isr24(void);
extern void isr25(void);
extern void isr26(void);
extern void isr27(void);
extern void isr28(void);
extern void isr29(void);
extern void isr30(void);
extern void isr31(void);
extern void irq0(void);
extern void irq1(void);
extern void irq2(void);
extern void irq3(void);
extern void irq4(void);
extern void irq5(void);
extern void irq6(void);
extern void irq7(void);
extern void irq8(void);
extern void irq9(void);
extern void irq10(void);
extern void irq11(void);
extern void irq12(void);
extern void irq13(void);
extern void irq14(void);
extern void irq15(void);

typedef struct {
    uint16_t limit;
    uint64_t base;
} __attribute__((packed)) DescriptorPointer;

typedef struct {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t ist;
    uint8_t attributes;
    uint16_t offset_middle;
    uint32_t offset_high;
    uint32_t zero;
} __attribute__((packed)) IdtEntry;

typedef struct {
    IdtEntry entries[256];
} __attribute__((packed)) Idt;

static Idt idt;

static void idt_set(int vector, void (*handler)(void), uint8_t attributes)
{
    uint64_t address = (uint64_t)handler;
    idt.entries[vector].offset_low = (uint16_t)(address & 0xffff);
    idt.entries[vector].selector = 0x08;
    idt.entries[vector].ist = 0;
    idt.entries[vector].attributes = attributes;
    idt.entries[vector].offset_middle = (uint16_t)((address >> 16) & 0xffff);
    idt.entries[vector].offset_high = (uint32_t)(address >> 32);
    idt.entries[vector].zero = 0;
}

void idt_init(void)
{
    DescriptorPointer pointer;
    void (*exceptions[32])(void) = {
        isr0,  isr1,  isr2,  isr3,  isr4,  isr5,  isr6,  isr7,
        isr8,  isr9,  isr10, isr11, isr12, isr13, isr14, isr15,
        isr16, isr17, isr18, isr19, isr20, isr21, isr22, isr23,
        isr24, isr25, isr26, isr27, isr28, isr29, isr30, isr31,
    };
    void (*irqs[16])(void) = {
        irq0, irq1, irq2,  irq3,  irq4,  irq5,  irq6,  irq7,
        irq8, irq9, irq10, irq11, irq12, irq13, irq14, irq15,
    };
    for (size_t index = 0; index < sizeof(Idt); ++index) {
        ((uint8_t *)&idt)[index] = 0;
    }
    for (int vector = 0; vector < 32; ++vector) {
        idt_set(vector, exceptions[vector], 0x8e);
    }
    for (int vector = 0; vector < 16; ++vector) {
        idt_set(32 + vector, irqs[vector], 0x8e);
    }
    pointer.limit = sizeof(Idt) - 1u;
    pointer.base = (uint64_t)&idt;
    idt_flush((uint64_t)&pointer);
}

static void irq_handler(uint64_t vector)
{
    if (vector == 0) {
        pit_on_tick();
        outb(0x20, 0x20);
        return;
    }
    if (vector == 1) {
        keyboard_on_scancode(inb(0x60));
        outb(0x20, 0x20);
        return;
    }
    if (vector >= 8) {
        outb(0xa0, 0x20);
    }
    outb(0x20, 0x20);
}

void isr_handler(Registers *registers)
{
    if (registers->vector >= 32 && registers->vector < 48) {
        irq_handler(registers->vector - 32);
        return;
    }
    kprintf("EXCEPTION vector=%u error=%x\n", (unsigned)registers->vector,
            (unsigned)registers->error);
    for (;;) {
        __asm__ volatile("cli; hlt");
    }
}

void idle_loop(void)
{
    for (;;) {
        __asm__ volatile("hlt");
    }
}
