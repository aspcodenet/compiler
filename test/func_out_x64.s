.intel_syntax noprefix
.text
.global add
add:
    push rbp
    mov rbp, rsp
    sub rsp, 16
    mov DWORD PTR [rbp - 4], ecx
    mov DWORD PTR [rbp - 8], edx
    movsxd rax, DWORD PTR [rbp - 4]
    push rax
    movsxd rax, DWORD PTR [rbp - 8]
    pop rbx
    add rbx, rax
    mov rax, rbx
    add rsp, 16
    pop rbp
    ret
.global main
main:
    push rbp
    mov rbp, rsp
    mov rax, 3
    mov edx, eax
    mov rax, 2
    mov ecx, eax
    call add
    pop rbp
    ret
