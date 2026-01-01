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
    push ebp
    mov ebp, esp
    mov eax, DWORD PTR g
    push eax
    mov eax, DWORD PTR u
    pop ebx
    add ebx, eax
    mov eax, ebx
    pop ebp
    ret
