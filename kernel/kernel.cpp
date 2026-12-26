#include "../kernel/kernel.hpp"

extern "C" void kernel_main() {
	init_obrazovky();

	char str[] = "> ";
	clear_obrazovky();
	kprint(str);

	isr_install();
	irq_install();


/*	uint8_t data_1[512] = {};
	disk_precist_sektor(1, data_1);
	data_1[0]++;

	kprint_at(i2a(data_1[0]), 0, 72);

	disk_zapsat_sektor(1, data_1); */

/*	kprint("test");
	disk_precist_sektor(0, data_1);
	for (uint8_t data : data_1) {
		kprint(i2a(data));
		kprint(' ');
	}
	kprint('\n');
*/
/*	kprint(string.str());
	kprint('\n');
	string.push_back('1');
	kprint(string.str());
	kprint('\n'); */
}

/*
void uzivatelsky_prikaz(char prikaz[]) {
	input_mody |= 1;
	if (strcmp(prikaz, "end") == 0 || strcmp(prikaz, "\\q") == 0) {
//		kprint("Zastavuji processor.", BARVA_MODRA, BARVA_ZELENA);
		exit(1);
	}
	else if (strcmp(prikaz, "test") == 0) {
		kprint("test");
	}
	else if (strcmp(prikaz, "print") == 0) {
		kprint('\n');
		kprint(hex2a(hex));
		kprint('\n');
	}
	else if (strcmp(prikaz, "cas") == 0) {
		kprint("runtime: ");
		kprint(i2a(cas));
		kprint(" ms");
	}
	else if (strcmp(prikaz, "page") == 0) {
		uint32_t fyzicka_adresa;
		uint32_t page = kmalloc(1000, 1, &fyzicka_adresa);

		char* page_str = {};
		page_str = hex2a(page);
		char* fyzicka_adresa_str = {};
		fyzicka_adresa_str = hex2a(fyzicka_adresa);
		kprint("Page: ");
		kprint(page_str);
		kprint(", fyzicka_adresa: ");
		kprint(fyzicka_adresa_str);
		kprint('\n');
	}
	else {
		kprint("prikaz, ktery jste zadal: ");
		kprint(prikaz);
	}
	kprint("\n> ");
	input_mody &= ~1;
}
*/
