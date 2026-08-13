hex_print16:
	pusha

	mov cx, 4
	.loop:
		mov ax, dx
		and ax, 0x000F

		add al, 0x30 ; ---- cislo + 48 = "cislo"
		cmp al, 0x3A
		jl $+4 ; ---- if (al < (0x30 + 10) [al <= "9"]) {skip letter addition}
		add al, 0x7 ; ---- if (al > "9") {0x30 + 0xA = 0x3A; 0x3A + 0x7 = 0x41 ("A")}

		mov bx, HEX_OUT + 1
		add bx, cx

		mov [bx], al ; ---- presunout znak v HEX (je v al) na misto, kam ukazuje bx (HEX_OUT + (5-index))

		ror dx, 4 ; dalsi HEX znak z dx

		loop .loop
	.ret:
		mov bx, HEX_OUT
		call print16

		popa
		ret

HEX_OUT:
	db "0x0000", 0
