[org 0x7C00]
KERNEL_OFFSET equ 0x1000

	mov [BOOT_DRIVE], dl ; ---- do 'dl' dal boot_drive BIOS
	mov bp, 0x9000 ; ---- stack
	mov sp, bp

	mov bx, INFO_REAL_MODE
	call print16

	call load_kernel ; ---- precist z disku
	call switch_to_pm

	jmp $ ; ---- sem by se program nemel dostat

BOOT_DRIVE: db 0
INFO_REAL_MODE: db "Started in 16-bit real mode...\n", 0
INFO_PROTECT_MODE: db "Landed in 32-bit protect mode...", 0
INFO_KERNEL_LOAD: db "Loading kernel into memory...\n", 0

%include "boot/disk16.asm"
%include "boot/print16.asm"
%include "boot/hex_print16.asm"
%include "boot/gdt32.asm"
%include "boot/print32.asm"
%include "boot/switch_to_32.asm"

[bits 16]

load_kernel:
	mov bx, INFO_KERNEL_LOAD
	call print16

	xor ax, ax
	mov es, ax
	mov bx, KERNEL_OFFSET
	mov dh, 40	; == 40 sektoru
	mov dl, [BOOT_DRIVE]
	call disk_load
	ret

[bits 32]

BEGIN_PM:
	mov ebx, INFO_PROTECT_MODE
	call print32
	call KERNEL_OFFSET

	jmp $

times 504 - ($ - $$) db 0
db 0xeb
db 0xfe
db "S"
db 0x1a
db "M"
db 0xF5
dw 0xaa55
