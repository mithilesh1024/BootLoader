BITS 32

section .text

global _start
extern kernel_main

_start:
    ;clear the direction flag before entering C
    cli
    cld

    ;Load data segment selectors
    mov ax, 0x10

    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    ;Initailize stack
    mov esp, 0x90000

    ; Call C function
    call kernel_main

.hang:
    cli
    hlt
    jmp .hang