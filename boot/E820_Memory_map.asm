;--------------------------------
; E820 Memory Map Collection
;--------------------------------

BITS 16

%define E820_BUFFER 0x0500
%define E820_MAX_ENTRIES 32

e820_collect:
    xor ebx, ebx    ; First E820 call
    xor bp, bp      ; Entry counter

    xor ax, ax
    mov es, ax      ; ES = 0

    mov di, E820_BUFFER

.e820_next:
    cmp bp, E820_MAX_ENTRIES
    jae .e820_done

    ; Extended attributes default to enabled
    mov dword [es:di + 20], 1

    mov eax, 0xE820
    mov edx, 0x534D4150     ; 'SMAP'
    mov ecx, 24

    int 0x15

    jc .e820_error

    ; Verify BIOS returned SMAP signature
    cmp eax, 0x534D4150
    jne .e820_error

    ; BIOS must return at least 20 bytes
    cmp ecx, 20
    jb .e820_error

    inc bp

    add di, 24

    ; EBX = 0 means no more entries
    test ebx, ebx
    jnz .e820_next

.e820_done:

    mov [e820_count], bp
    mov [0x0800], bp
    clc
    ret

.e820_error:

    mov word [e820_count], 0
    stc
    ret

e820_error:
    mov si, e820_error_msg
    call print_string
    jmp halt

e820_count dw 0