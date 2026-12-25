BITS 16
ORG 0x7C00

start:
    cli

    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7c00

    mov [boot_drive], dl

    ;---------------------------
    ; Load Kernel from disk
    ;---------------------------

    mov si, dap
    mov dl, [boot_drive]
    mov ah, 0x42
    int 0x13

    jc disk_error

    ;---------------------------
    ; Enable A20
    ;---------------------------

    in al, 0x92
    or al, 2
    out 0x92, al

    ;---------------------------
    ; Load GPT
    ;---------------------------

    lgdt [gdt_descriptor]

    ;---------------------------
    ; Enter protected mode
    ;---------------------------

    mov eax, cr0
    or eax, 1
    mov cr0, eax

    jmp dword 0x08:protected_mode

disk_error:
    mov si, error_msg

.print:
    lodsb
    test al, al
    jz .stop

    mov ah, 0x0E
    int 0x10
    jmp .print

.stop:
    hlt
    jmp .stop

;---------------------------
; GDT
;---------------------------

align 8

gdt_start:
    dq 0x0000000000000000

    ; Code segment
    dq 0x00CF9A000000FFFF

    ; Data Segment
    dq 0x00CF92000000FFFF

gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

;---------------------------
; Protected Mode
;---------------------------

BITS 32

protected_mode:
    mov ax, 0x10

    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    mov esp, 0x90000

    ; Jump to kernel Entry
    jmp 0x08:0x10000

;---------------------------
; Disk Address Packet
;---------------------------

BITS 16

boot_drive db 0

dap:
    db 0x10
    db 0
    dw 32
    dw 0
    dw 0x1000
    dq 1

error_msg db 'Disk read failed!', 0
times 510 - ($ - $$) db 0
dw 0xAA55