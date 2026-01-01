	.file	"global.c"
	.intel_syntax noprefix
	.text
	.globl	g
	.data
	.align 4
g:
	.long	5
	.globl	u
	.bss
	.align 4
u:
	.space 4
	.text
	.globl	main
	.def	main;	.scl	2;	.type	32;	.endef
main:
	push	rbp
	mov	rbp, rsp
	sub	rsp, 32
	call	__main
	mov	edx, DWORD PTR g[rip]
	mov	eax, DWORD PTR u[rip]
	add	eax, edx
	leave
	ret
	.def	__main;	.scl	2;	.type	32;	.endef
	.ident	"GCC: (Rev8, Built by MSYS2 project) 15.2.0"
