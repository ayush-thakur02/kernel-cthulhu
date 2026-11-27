/* SPDX-License-Identifier: MIT */
#include "io.h"

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_MEMORY ((volatile uint16_t *)0xb8000)

static size_t cursor_row;
static size_t cursor_column;
static uint8_t color = 0x07;

void vga_init(void)
{
    cursor_row = 0;
    cursor_column = 0;
    for (size_t index = 0; index < VGA_WIDTH * VGA_HEIGHT; ++index) {
        VGA_MEMORY[index] = (uint16_t)color << 8 | ' ';
    }
}

static void scroll(void)
{
    if (cursor_row < VGA_HEIGHT) {
        return;
    }
    for (size_t row = 1; row < VGA_HEIGHT; ++row) {
        for (size_t column = 0; column < VGA_WIDTH; ++column) {
            VGA_MEMORY[(row - 1) * VGA_WIDTH + column] =
                VGA_MEMORY[row * VGA_WIDTH + column];
        }
    }
    for (size_t column = 0; column < VGA_WIDTH; ++column) {
        VGA_MEMORY[(VGA_HEIGHT - 1) * VGA_WIDTH + column] =
            (uint16_t)color << 8 | ' ';
    }
    cursor_row = VGA_HEIGHT - 1;
}

void vga_putc(char character)
{
    if (character == '\n') {
        cursor_column = 0;
        ++cursor_row;
        scroll();
        return;
    }
    if (character == '\r') {
        cursor_column = 0;
        return;
    }
    VGA_MEMORY[cursor_row * VGA_WIDTH + cursor_column] =
        (uint16_t)color << 8 | (uint8_t)character;
    ++cursor_column;
    if (cursor_column == VGA_WIDTH) {
        cursor_column = 0;
        ++cursor_row;
        scroll();
    }
}

void kputc(char character)
{
    serial_putc(character);
    vga_putc(character);
}

void kputs(const char *text)
{
    while (*text != '\0') {
        kputc(*text++);
    }
}
