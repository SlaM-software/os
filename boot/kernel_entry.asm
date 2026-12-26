[bits 32]

global _start

extern pre_kernel
extern kernel_main
extern _bss_start
extern _bss_end

_start:
	; nulovani .bss
;	mov edi, _bss_start
;	mov ecx, _bss_end
;	sub ecx, edi
;	xor eax, eax
;	rep stosb

	call pre_kernel

	call kernel_main

	; sem by se CPU nikdy nemel dostat, ale pokud ano, tak bude v loopu
	jmp $
