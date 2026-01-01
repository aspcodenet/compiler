.intel_syntax noprefix
.text
.global main
main:
    push rbp
    mov rbp, rsp
    sub rsp, 16
    mov rax, 2
    mov DWORD PTR [rbp - 4], eax
    movsxd rax, DWORD PTR [rbp - 4]
    push rax
    mov rax, 3
    pop rbx
    add rbx, rax
    mov rax, rbx
    mov DWORD PTR [rbp - 4], eax
    mov rax, 65
    mov BYTE PTR [rbp - 5], al
    movsxd rax, DWORD PTR [rbp - 4]
    push rax
    movsx eax, BYTE PTR [rbp - 5]
    movsxd rax, eax
    pop rbx
    add rbx, rax
    mov rax, rbx
    add rsp, 16
    pop rbp
    ret
