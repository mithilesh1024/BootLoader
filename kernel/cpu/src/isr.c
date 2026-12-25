#include "isr.h"
#include "stdio.h"

void exception_handler(struct registers *regs)
{
    printf("CPU EXCEPTION\n");

    printf("Interrupt Number: %d\n", regs->int_no);
    printf("Error Code: %d\n", regs->err_code);

    while (1) {
        __asm__ volatile ("cli; hlt");
    }
}