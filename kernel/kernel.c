// #include "print.h"
#include <stdio.h>
#include "vga.h"
#include "idt.h"
#include "e820.h"

void kernel_main(void) {
    terminal_initialize();

    printf("Welcome to My OS!\n");

    idt_init();
    printf("IDT initialized!\n");

    e820_print_map();

    while(1) {
        __asm__ volatile("hlt");
    }
}