.intel_syntax noprefix
.text
.global add
add:
    push ebp
    mov ebp, esp
    sub esp, 16
    mov eax, DWORD PTR [ebp + 8]
    mov DWORD PTR [ebp - 4], eax
    mov eax, DWORD PTR [ebp + 12]
    mov DWORD PTR [ebp - 8], eax
    mov eax, DWORD PTR [ebp - 4]
    push eax
    mov eax, DWORD PTR [ebp - 8]
    pop ebx
    add ebx, eax
    mov eax, ebx
    add esp, 16
    pop ebp
    ret
.global main
main:
    push ebp
    mov ebp, esp
    mov eax, 3
    push eax
    mov eax, 2
    push eax
    call add
    add esp, 8
    pop ebp
    ret
