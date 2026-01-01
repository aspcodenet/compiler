.intel_syntax noprefix
.text
.global main
main:
    push ebp
    mov ebp, esp
    sub esp, 16
    mov eax, 1
    mov DWORD PTR [ebp - 4], eax
    mov eax, 2
    mov DWORD PTR [ebp - 8], eax
    mov eax, DWORD PTR [ebp - 4]
    push eax
    mov eax, DWORD PTR [ebp - 8]
    pop ebx
    add ebx, eax
    mov eax, ebx
    mov DWORD PTR [ebp - 12], eax
    mov eax, DWORD PTR [ebp - 12]
    add esp, 16
    pop ebp
    ret
