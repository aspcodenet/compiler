.intel_syntax noprefix
.text
.global main
main:
    push rbp
    mov rbp, rsp
    sub rsp, 16
    mov rax, 1
    mov DWORD PTR [rbp - 4], eax
    mov rax, 2
    mov DWORD PTR [rbp - 8], eax
    movsxd rax, DWORD PTR [rbp - 4]
    push rax
    movsxd rax, DWORD PTR [rbp - 8]
    pop rbx
    add rbx, rax
    mov rax, rbx
    mov DWORD PTR [rbp - 12], eax
    movsxd rax, DWORD PTR [rbp - 12]
    add rsp, 16
    pop rbp
    ret
