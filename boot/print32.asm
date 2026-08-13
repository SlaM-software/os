[bits 32]

VIDEO_MEMORY equ 0xb8000
WHITE_ON_BLACK equ 0x0f

print32:
	pusha
	mov edx, VIDEO_MEMORY

	.loop:
		mov al, [ebx]
		mov ah, WHITE_ON_BLACK

		cmp al, 0
		je .ret

		mov [edx], ax
		inc ebx ; ---- dalsi znak

		inc edx ; -+--- stejne jako add edx, 2 ale o 1 byte mensi
		inc edx ; /

		jmp .loop

	.ret:
		popa
		ret
