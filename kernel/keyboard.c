/* SPDX-License-Identifier: MIT */
#include "idt.h"

#include "io.h"
#include "memory.h"

static RingBuffer keyboard_ring;
static char keyboard_buffer[64];

static char scancode_to_ascii(uint8_t scancode)
{
    static const char map[128] = {
        0,   27,  '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=',
        '\b', '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']',
        '\n', 0,   'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
        0,   '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,   '*',
        0,   ' ', 0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    };
    if (scancode >= 128u) {
        return 0;
    }
    return map[scancode];
}

void keyboard_init(void)
{
    ring_init(&keyboard_ring, keyboard_buffer, sizeof(keyboard_buffer));
    while ((inb(0x64) & 0x01) != 0) {
        (void)inb(0x60);
    }
}

void keyboard_on_scancode(uint8_t scancode)
{
    char character = scancode_to_ascii(scancode);
    if (character != 0) {
        (void)ring_push(&keyboard_ring, character);
    }
}

int keyboard_getchar(char *character)
{
    return ring_pop(&keyboard_ring, character);
}
