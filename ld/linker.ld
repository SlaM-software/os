ENTRY(_start)

SECTIONS {
	. = 0x00001000; /* to, kde zacina kernel */
	_kernel_start = .;

	.text : {
		*(.text*)
	}

	.rodata : {
		*(.rodata*)
	}

	.data : {
		_data_start = .;
		*(.data*)
		_data_end = .;
	}

	.bss : {
		_bss_start = .;
		*(.bss*)
		*(COMMON)
		_bss_end = .;
	}

	_kernel_end = .;
}
