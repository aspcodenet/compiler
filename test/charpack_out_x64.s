.intel_syntax noprefix
.global main
main:
    push rbp
    mov rbp, rsp
    sub rsp, 16
    mov rax, 65
    mov BYTE PTR [rbp - 1], al
    mov rax, 66
    mov BYTE PTR [rbp - 2], al
    mov rax, 5
    mov DWORD PTR [rbp - 8], eax
    mov rax, 67
    mov BYTE PTR [rbp - 9], al
    movsx rax, BYTE PTR [rbp - 1]
    push rax
    movsx rax, BYTE PTR [rbp - 2]
    pop rbx
    add rbx, rax
    mov rax, rbx
    push rax
    movsx rax, BYTE PTR [rbp - 9]
    pop rbx
    add rbx, rax
    mov rax, rbx
    push rax
    movsxd rax, DWORD PTR [rbp - 8]
    pop rbx
    add rbx, rax
    mov rax, rbx
    add rsp, 16
    pop rbp
    ret
