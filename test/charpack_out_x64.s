.intel_syntax noprefix
.text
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
    movsx eax, BYTE PTR [rbp - 1]
    movsxd rax, eax
    push rax
    movsx eax, BYTE PTR [rbp - 2]
    movsxd rax, eax
    pop rbx
    add rbx, rax
    mov rax, rbx
    push rax
    movsx eax, BYTE PTR [rbp - 9]
    movsxd rax, eax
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
