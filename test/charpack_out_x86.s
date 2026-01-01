.intel_syntax noprefix
.text
.global main
main:
    push ebp
    mov ebp, esp
    sub esp, 16
    mov eax, 65
    mov BYTE PTR [ebp - 1], al
    mov eax, 66
    mov BYTE PTR [ebp - 2], al
    mov eax, 5
    mov DWORD PTR [ebp - 8], eax
    mov eax, 67
    mov BYTE PTR [ebp - 9], al
    movsx eax, BYTE PTR [ebp - 1]
    push eax
    movsx eax, BYTE PTR [ebp - 2]
    pop ebx
    add ebx, eax
    mov eax, ebx
    push eax
    movsx eax, BYTE PTR [ebp - 9]
    pop ebx
    add ebx, eax
    mov eax, ebx
    push eax
    mov eax, DWORD PTR [ebp - 8]
    pop ebx
    add ebx, eax
    mov eax, ebx
    add esp, 16
    pop ebp
    ret
