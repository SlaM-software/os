ENTRY(_start)

SECTIONS {
	. = 0x00001000; /* to, kde zacina kernel */
	_kernel_start = .;

	.text : ALIGN(4K) {
		*(.text*)
	}

	.rodata : ALIGN(4K) {
		*(.rodata*)
	}

	.data : ALIGN(4K) {
		_data_start = .;
		*(.data*)
		_data_end = .;
	}

	.bss : ALIGN(4K) {
		_bss_start = .;
		*(.bss*)
		*(COMMON)
		_bss_end = .;
	}

	_kernel_end = .;
}
