print16:
	pusha

;	mov ah, 0x0e
	.loop:
		mov al, [bx]
		cmp al, 0
		je .ret

		cmp al, '\' ; ---- escape kody
		je .escape_kod

		mov ah, 0x0e
		int 0x10

		inc bx
		jmp .loop

	.escape_kod:
		inc bx

		mov al, [bx]
		cmp al, 0
		je .ret

		cmp al, 'n'
		jne $+5

		call endl16
;		int 0x10

		inc bx
		jmp .loop

	.ret:
		popa
		ret

endl16:
	pusha

	mov ax, 0x0e0a ; ---- stejne jako (mov ah, 0x0e); (mov al, 0x0a)

	int 0x10
	mov al, 0x0d
	int 0x10

	popa
	ret
