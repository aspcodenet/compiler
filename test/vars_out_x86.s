.intel_syntax noprefix
.text
.global main
main:
    push ebp
    mov ebp, esp
    sub esp, 16
    mov eax, 2
    mov DWORD PTR [ebp - 4], eax
    mov eax, DWORD PTR [ebp - 4]
    push eax
    mov eax, 3
    pop ebx
    add ebx, eax
    mov eax, ebx
    mov DWORD PTR [ebp - 4], eax
    mov eax, 65
    mov BYTE PTR [ebp - 5], al
    mov eax, DWORD PTR [ebp - 4]
    push eax
    movsx eax, BYTE PTR [ebp - 5]
    pop ebx
    add ebx, eax
    mov eax, ebx
    add esp, 16
    pop ebp
    ret
