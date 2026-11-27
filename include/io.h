/* SPDX-License-Identifier: MIT */
#ifndef KERNEL_CTHULHU_IO_H
#define KERNEL_CTHULHU_IO_H

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

void serial_init(void);
void serial_putc(char character);
void serial_puts(const char *text);
int serial_try_read(char *character);

void vga_init(void);
void vga_putc(char character);

void kputc(char character);
void kputs(const char *text);
int ksnprintf(char *buffer, size_t capacity, const char *format, ...);
int kvsnprintf(char *buffer, size_t capacity, const char *format, va_list args);
void kprintf(const char *format, ...);

static inline void outb(uint16_t port, uint8_t value)
{
    __asm__ volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}

static inline uint8_t inb(uint16_t port)
{
    uint8_t value;
    __asm__ volatile("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

static inline void io_wait(void)
{
    outb(0x80, 0);
}

#endif /* KERNEL_CTHULHU_IO_H */
