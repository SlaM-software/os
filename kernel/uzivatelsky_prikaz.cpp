#include "../kernel/uzivatelsky_prikaz.hpp"

extern uint32_t _kernel_end;

const char prompt[] = "> ";
const uint128_t cislo = 0x132465798ACBDFE;

void uzivatelsky_prikaz(char prikaz[]) {
	if (prikaz[0] == '\0') { goto konec;}
	input_mody |= 1;
	if (strcmp(prikaz, "end") == 0 || strcmp(prikaz, "\\q") == 0) {
		exit(1);
	}
	else if (strcmp(prikaz, "test") == 0) {
		kprint("test");
	}
	else if (strcmp(prikaz, "print") == 0) {
		kprint(hex2a(cislo));
	}
	else if (strcmp(prikaz, "cas") == 0) {
		kprint("runtime: ");
		kprint(i2a(cas));
		kprint(" ms");
	}
	else if (strcmp(prikaz, "page") == 0) {
		uint32_t fyzicka_adresa;
		uint32_t page = kmalloc(0x100, 1, &fyzicka_adresa);

		kprint("_kernel_end: ");
		kprint(hex2a((uint32_t)&_kernel_end));
		kprint('\n');
		kprint("Page: ");
		kprint(hex2a(page));
		kprint(", fyzicka adresa: ");
		kprint(hex2a(fyzicka_adresa));
//		kprint('\n');
	}
	else if (strcmp(prikaz, "bitset") == 0) {
		std::bitset<12> test_bs(0);

		kprint(i2a(test_bs[0]));
		kprint('\n');

		test_bs.set(0);
		kprint(i2a(test_bs[0]));
		kprint('\n');

		test_bs.flip(1);
		kprint(i2a(test_bs[1]));
		kprint('\n');

		for (uint8_t i = 0; i < test_bs.size(); i++) {
			kprint(i2a(test_bs.at(i)));
		}
		kprint('\n');

		uint16_t index = test_bs.prvni(0);
		kprint(i2a(index));
		kprint('\n');

		kprint(i2a(test_bs.size()));
	}
	else if (strcmp(prikaz, "write") == 0) {
		uint8_t data_w[512] = {'5'};
		disk_zapsat_sektor(1, data_w);
	}
	else if (strcmp(prikaz, "read") == 0) {
		uint8_t data_r[512] = {};
		disk_precist_sektor(1, data_r);

		kprint("prectea data:");
		for (uint16_t i = 0; i < 512; i++) {
			kprint(hex2a(data_r[i]));
			kprint(' ');
		}
	}
	else if (strcmp(prikaz, "disk") == 0) {
		uint8_t data_w[512] = {'A', 'B', 'C'};
		uint8_t data_r[512] = {};

		kprint("data k zapsani: ");
		for (uint8_t i = 0; i < 3; i++) {
			kprint(hex2a(data_w[i]));
			kprint(' ');
		}
		kprint('\n');

		disk_zapsat_sektor(1, data_w);

		disk_precist_sektor(1, data_r);

		kprint("prectea data: ");
		for (uint8_t i = 0; i < 3; i++) {
			kprint(hex2a(data_r[i]));
			kprint(' ');
		}
	}
	else if (strcmp(prikaz, "clear") == 0) {
		clear_obrazovky();
	}
	else if (strcmp(prikaz, "format_disku") == 0) {
//		kprint(i2a(disk_format_zjistit()));
	}
	else {
		kprint("neznamy prikaz: ");
		kprint(prikaz);
	}

	kprint('\n');

	konec:
		kprint(prompt);
		input_mody &= ~1;
}
