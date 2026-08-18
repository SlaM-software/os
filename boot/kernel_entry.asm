global _start;
[bits 32]

_start:
	[extern pre_kernel]
	[extern kernel_main]
	call pre_kernel
	call kernel_main

	// sem by se CPU nikdy nemel dostat, ale pokud ano, tak bude v loopu
	jmp $
