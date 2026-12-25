BITS 32

global isr0
global isr_common

extern exception_handler

isr0:
    push dword 0    ; Dummy error code
    push dword 0    ; Exception number 0

    jmp isr_common


isr_common:
    pusha

    ; Pass current ESP as argument to C
    mov eax, esp
    push eax

    call exception_handler

    ; Clean up C argument
    add esp, 4

    ; Restore general -purpose register
    popa

    ; Remove execption number and error code
    add esp, 8

    ; Return from interrupt
    iret