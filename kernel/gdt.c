/* SPDX-License-Identifier: MIT */
#include "idt.h"

#include <stdint.h>

extern void gdt_flush(uint64_t descriptor);
extern void tss_flush(void);

typedef struct {
    uint16_t limit;
    uint64_t base;
} __attribute__((packed)) DescriptorPointer;

typedef struct {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t base_middle;
    uint8_t access;
    uint8_t granularity;
    uint8_t base_high;
} __attribute__((packed)) GdtEntry;

typedef struct {
    uint32_t reserved;
    uint64_t rsp0;
    uint64_t rsp1;
    uint64_t rsp2;
    uint64_t reserved2;
    uint64_t ist[7];
    uint64_t reserved3;
    uint16_t reserved4;
    uint16_t iomap_base;
} __attribute__((packed)) Tss;

typedef struct {
    GdtEntry entries[7];
} __attribute__((packed)) Gdt;

static Gdt gdt;
static Tss tss;

static void gdt_set(int index, uint32_t base, uint32_t limit, uint8_t access,
                    uint8_t granularity)
{
    gdt.entries[index].base_low = (uint16_t)(base & 0xffff);
    gdt.entries[index].base_middle = (uint8_t)((base >> 16) & 0xff);
    gdt.entries[index].base_high = (uint8_t)((base >> 24) & 0xff);
    gdt.entries[index].limit_low = (uint16_t)(limit & 0xffff);
    gdt.entries[index].granularity =
        (uint8_t)(((limit >> 16) & 0x0f) | (granularity & 0xf0));
    gdt.entries[index].access = access;
}

void gdt_init(void)
{
    DescriptorPointer pointer;
    uint64_t tss_base = (uint64_t)&tss;
    uint32_t tss_limit = sizeof(Tss) - 1u;
    for (size_t index = 0; index < sizeof(Tss); ++index) {
        ((uint8_t *)&tss)[index] = 0;
    }
    tss.iomap_base = sizeof(Tss);
    gdt_set(0, 0, 0, 0, 0);
    gdt_set(1, 0, 0xfffff, 0x9a, 0xa0);
    gdt_set(2, 0, 0xfffff, 0x92, 0xa0);
    gdt_set(3, 0, 0xfffff, 0xfa, 0xa0);
    gdt_set(4, 0, 0xfffff, 0xf2, 0xa0);
    gdt_set(5, (uint32_t)(tss_base & 0xffffffffu),
            (uint32_t)(tss_limit & 0xffff), 0x89, 0x00);
    gdt_set(6, (uint32_t)(tss_base >> 32), (uint32_t)(tss_limit >> 16), 0x00,
            0x00);
    pointer.limit = sizeof(Gdt) - 1u;
    pointer.base = (uint64_t)&gdt;
    gdt_flush((uint64_t)&pointer);
    tss_flush();
}
