// #include "print.h"
#include <stdio.h>
#include "vga.h"
#include "idt.h"

void kernel_main(void) {
    terminal_initialize();

    printf("Welcome to My OS!\n");

    idt_init();

    volatile int numerator = 10;
    volatile int denominator = 0;

    printf("Triggering divide by zero...\n");

    int result = numerator / denominator;

    printf("Result: %d\n", result);

    printf("IDT initialized!\n");
    while(1) {
        __asm__ volatile("hlt");
    }
}