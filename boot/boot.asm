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
    ; Collect E820 memory map
    ;---------------------------

    call e820_collect
    jc e820_error

    mov si, count_msg
    call print_string

    mov ax, [e820_count]
    call print_uint16

    mov si, newline_msg
    call print_string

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
    call print_string
    jmp halt

.done:
    ret

halt:
    cli
    hlt
    jmp halt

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

count_msg      db 'E820 entries: ', 0
newline_msg    db 13, 10, 0
error_msg      db 'Disk read failed!', 0
e820_error_msg db 'E820 collection failed!', 0

; E820 memory map routine
%include "boot/E820_Memory_map.asm"
%include "boot/printUint16.asm"

times 510 - ($ - $$) db 0
dw 0xAA55