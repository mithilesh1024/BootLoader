#include "isr.h"
#include "stdio.h"

static uint32_t read_cr2(void)
{
    uint32_t address;

    __asm__ volatile (
        "mov %%cr2, %0"
        : "=r"(address)
    );

    return address;
}

void exception_handler(struct registers *regs)
{
    printf("CPU EXCEPTION\n");

    printf("Interrupt Number: %d\n", regs->int_no);
    if (regs->int_no == 14) {
        uint32_t fault_address = read_cr2();

        printf("Page Fault Address: 0x%x\n", fault_address);
        printf("Page Fault Error Code: 0x%x\n", regs->err_code);
    }else {
        printf("Error Code: %d\n", regs->err_code);
    }

    printf("\n--- Register Dump ---\n");

    printf("EAX    : 0x%x\n", regs->eax);
    printf("EBX    : 0x%x\n", regs->ebx);
    printf("ECX    : 0x%x\n", regs->ecx);
    printf("EDX    : 0x%x\n", regs->edx);

    printf("ESI    : 0x%x\n", regs->esi);
    printf("EDI    : 0x%x\n", regs->edi);
    printf("EBP    : 0x%x\n", regs->ebp);
    printf("ESP    : 0x%x\n", regs->esp);

    printf("EIP    : 0x%x\n", regs->eip);
    printf("CS     : 0x%x\n", regs->cs);
    printf("EFLAGS : 0x%x\n", regs->eflags);

    while (1) {
        __asm__ volatile ("cli; hlt");
    }
}