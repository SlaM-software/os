; ---- nacist 'dh' sektoru z drive 'dl' do ES:BX
disk_load:
	pusha

	push dx

	mov ah, 0x02 ; ---- BIOS argument pro cteni
	mov al, dh   ; ---- pocet sektoru na precteni
	mov cl, 0x03 ; ---- sektor zacatku kernelu (0x01 ... 0x11)

	mov ch, 0x00 ; ---- cylindr (0x00 ... 3FF, vrchni dva bity v 'cl')
	mov dh, 0x00 ; ---- cislo hlavice

	; --- [es:bx] <- ukazatel na misto, kde budou ulozena data
	int 0x13 ; ---- BIOS interrupt pro cteni
	jc chyba_disk

	pop dx
	cmp al, dh ; ---- BIOS nastavi 'al' na pocet prectenych sektoru
	jne chyba_sektory

	popa
	ret

chyba_disk:
	mov bx, STR_CHYBA_DISK
	call print16
	mov dh, ah ; ---- ah = chybovy kod, dl = disk ktery spusobil chybu
	call hex_print16

	jmp $

chyba_sektory:
	mov bx, STR_CHYBA_SEKTORY
	call print16

	jmp $

STR_CHYBA_DISK: db "Chyba pri cteni disku!\nchybovy kod: ", 0
STR_CHYBA_SEKTORY: db "Chyba pri cteni sektoru!\n", 0
