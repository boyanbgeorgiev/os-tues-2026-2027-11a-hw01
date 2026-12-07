default rel

section .data
    number db "0099", 0
    buffer times 20 db 0

section .text
    global _start

parse:
    mov rbx, 0
.next:
    movzx rax, byte[rsi]
    cmp rax, 0
    je .done
    sub rax, '0'
    imul rbx, 10
    add rbx, rax
    inc rsi
    jmp .next
.done:
    ret

print:
    mov rax, rbx
    mov rcx, 10
    mov r8, 0
    lea rsi, [buffer + 20]
.next:
    mov rdx, 0
    div rcx
    add rdx, '0'
    dec rsi
    mov [rsi], dl
    inc r8
    cmp rax, 0
    jne .next
    
    mov rax, 1
    mov rdi, 1
    mov rdx, r8
    
    syscall
    ret

_start:
    mov rsi, number
    call parse

    add rbx, 1

    call print

    mov rax, 60
    mov rdi, 0
    syscall
