.intel_syntax noprefix
.data
.global g
g:
    .long 5
.global u
u:
    .long 0
.text
.global main
main:
    push rbp
    mov rbp, rsp
    movsxd rax, DWORD PTR g[rip]
    push rax
    movsxd rax, DWORD PTR u[rip]
    pop rbx
    add rbx, rax
    mov rax, rbx
    pop rbp
    ret
