// #include "print.h"
#include <stdio.h>
#include "vga.h"

void kernel_main(void) {

    terminal_initialize();

    volatile unsigned short *video = (unsigned short *) 0xB8000;

    const char *message = "Hello from C!";

    printf(message);

    while(1) {
        __asm__ volatile("hlt");
    }
}