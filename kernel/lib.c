/* SPDX-License-Identifier: MIT */
#include "io.h"

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

void *memset(void *destination, int value, size_t count)
{
    unsigned char *bytes = (unsigned char *)destination;
    for (size_t index = 0; index < count; ++index) {
        bytes[index] = (unsigned char)value;
    }
    return destination;
}

void *memcpy(void *destination, const void *source, size_t count)
{
    unsigned char *to = (unsigned char *)destination;
    const unsigned char *from = (const unsigned char *)source;
    for (size_t index = 0; index < count; ++index) {
        to[index] = from[index];
    }
    return destination;
}

size_t strlen(const char *text)
{
    size_t length = 0;
    while (text[length] != '\0') {
        ++length;
    }
    return length;
}

int strcmp(const char *left, const char *right)
{
    while (*left != '\0' && *left == *right) {
        ++left;
        ++right;
    }
    return (unsigned char)*left - (unsigned char)*right;
}

int strncmp(const char *left, const char *right, size_t count)
{
    for (size_t index = 0; index < count; ++index) {
        unsigned char a = (unsigned char)left[index];
        unsigned char b = (unsigned char)right[index];
        if (a != b || a == '\0') {
            return a - b;
        }
    }
    return 0;
}

static void write_char(char *buffer, size_t capacity, size_t *position, char value)
{
    if (*position + 1u < capacity) {
        buffer[*position] = value;
    }
    ++(*position);
}

static void write_string(char *buffer, size_t capacity, size_t *position,
                         const char *text)
{
    while (*text != '\0') {
        write_char(buffer, capacity, position, *text++);
    }
}

static void write_unsigned(char *buffer, size_t capacity, size_t *position,
                           uint64_t value, unsigned base, int width, char pad)
{
    char digits[32];
    int count = 0;
    if (value == 0) {
        digits[count++] = '0';
    }
    while (value > 0) {
        unsigned digit = (unsigned)(value % base);
        digits[count++] = (char)(digit < 10 ? '0' + digit : 'a' + digit - 10);
        value /= base;
    }
    while (count < width) {
        digits[count++] = pad;
    }
    while (count > 0) {
        write_char(buffer, capacity, position, digits[--count]);
    }
}

int kvsnprintf(char *buffer, size_t capacity, const char *format, va_list args)
{
    size_t position = 0;
    while (*format != '\0') {
        if (*format != '%') {
            write_char(buffer, capacity, &position, *format++);
            continue;
        }
        ++format;
        char pad = ' ';
        int width = 0;
        if (*format == '0') {
            pad = '0';
            ++format;
        }
        while (*format >= '0' && *format <= '9') {
            width = width * 10 + (*format - '0');
            ++format;
        }
        switch (*format) {
        case 's':
            write_string(buffer, capacity, &position, va_arg(args, const char *));
            break;
        case 'c':
            write_char(buffer, capacity, &position, (char)va_arg(args, int));
            break;
        case 'd':
        case 'i': {
            int64_t value = va_arg(args, int);
            if (value < 0) {
                write_char(buffer, capacity, &position, '-');
                value = -value;
            }
            write_unsigned(buffer, capacity, &position, (uint64_t)value, 10, width, pad);
            break;
        }
        case 'u':
            write_unsigned(buffer, capacity, &position, va_arg(args, unsigned), 10, width, pad);
            break;
        case 'x':
            write_unsigned(buffer, capacity, &position, va_arg(args, unsigned), 16, width, pad);
            break;
        case 'p':
            write_char(buffer, capacity, &position, '0');
            write_char(buffer, capacity, &position, 'x');
            write_unsigned(buffer, capacity, &position,
                           (uintptr_t)va_arg(args, void *), 16, 16, '0');
            break;
        case '%':
            write_char(buffer, capacity, &position, '%');
            break;
        default:
            write_char(buffer, capacity, &position, '%');
            write_char(buffer, capacity, &position, *format);
            break;
        }
        if (*format != '\0') {
            ++format;
        }
    }
    if (capacity > 0) {
        size_t end = position < capacity ? position : capacity - 1u;
        buffer[end] = '\0';
    }
    return (int)position;
}

int ksnprintf(char *buffer, size_t capacity, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    int result = kvsnprintf(buffer, capacity, format, args);
    va_end(args);
    return result;
}

#ifndef HOST_TEST
void kprintf(const char *format, ...)
{
    char buffer[512];
    va_list args;
    va_start(args, format);
    (void)kvsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    kputs(buffer);
}
#endif
