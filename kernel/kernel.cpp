#include "../kernel/kernel.hpp"

extern "C" void kernel_main() {
	init_obrazovky();

	char str[] = "> ";
	clear_obrazovky();
	kprint(str);

	isr_install();
	irq_install();

	LBA48_init();

	uint8_t data_1[512] = {};
	disk_precist_sektor_LBA28(1, data_1);
	data_1[447]++;

	kprint_at(i2a(data_1[447]), 0, 72);

	disk_zapsat_sektor_LBA28(1, data_1);
}
