
BITS 16

; --------------------------------
; print_string
;
; Input:
;   DS:SI = address of null-terminated string
;
; Output:
;   Prints string using BIOS INT 10h
; --------------------------------

print_string:
    lodsb
    test al, al
    jz .done

    ; Preserve registers around BIOS call
    push ax
    push bx
    push si

    mov ah, 0x0E
    xor bh, bh
    int 0x10

    pop si
    pop bx
    pop ax

    jmp print_string

.done:
    ret


; --------------------------------
; print_uint16
;
; Input:
;   AX = unsigned 16-bit integer
;
; Output:
;   Prints decimal representation
; --------------------------------

print_uint16:
    pusha

    xor cx, cx
    mov bx, 10

.divide_loop:
    xor dx, dx
    div bx

    add dl, '0'
    push dx
    inc cx

    test ax, ax
    jnz .divide_loop

.print_loop:
    pop ax

    push bx
    push cx

    mov ah, 0x0E
    xor bh, bh
    int 0x10

    pop cx
    pop bx

    loop .print_loop

    popa
    ret
