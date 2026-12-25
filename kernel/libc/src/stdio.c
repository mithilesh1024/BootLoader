#include "stdio.h"

#include <vga.h>
#include <stddef.h>
#include <stdint.h>

/* convert integer to string */
static void itoa(int value, char* buffer)
{
    char temp[32];
    int i = 0;
    int is_negative = 0;

    if (value == 0) {
        buffer[0] = '0';
        buffer[1] = '\0';
        return;
    }

    if (value < 0) {
        is_negative = 1;
        value = -value;
    }

    while (value > 0) {
        temp[i++] = (value % 10) + '0';
        value /= 10;
    }

    if (is_negative)
        temp[i++] = '-';

    int j = 0;
    while (i > 0)
        buffer[j++] = temp[--i];

    buffer[j] = '\0';
}

/* convert hex */
static void itox(unsigned int value, char* buffer)
{
    const char* hex = "0123456789ABCDEF";
    char temp[32];
    int i = 0;
    int j = 0;
    buffer[j++] = '0';
    buffer[j++] = 'x';
    if (value == 0) {
        buffer[j++] = '0';
        buffer[j++] = '\0';
        return;
    }

    while (value > 0) {
        temp[i++] = hex[value % 16];
        value /= 16;
    }

    while (i > 0)
        buffer[j++] = temp[--i];

    buffer[j] = '\0';
}

/* printf */
void printf(const char* format, ...)
{
    __builtin_va_list args;
    __builtin_va_start(args, format);

    char buffer[32];

    for (int i = 0; format[i] != '\0'; i++) {
        if (format[i] == '%') {
            i++;

            switch (format[i]) {
                case 's': {
                    char* str = __builtin_va_arg(args, char*);
                    terminal_writestring(str);
                    break;
                }

                case 'd': {
                    int val = __builtin_va_arg(args, int);
                    itoa(val, buffer);
                    terminal_writestring(buffer);
                    break;
                }

                case 'x': {
                    int val = __builtin_va_arg(args, int);
                    itox(val, buffer);
                    terminal_writestring(buffer);
                    break;
                }

                case '%':
                    terminal_putchar('%');
                    break;
            }
        } else {
            terminal_putchar(format[i]);
        }
    }

    __builtin_va_end(args);
}
