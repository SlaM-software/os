#include "../kernel/kernel.h"

const uint8_t hex = 0x3a;

extern "C" void kernel_main() {
	clear_obrazovky();

	isr_install();
	irq_install();

	kprint("napiste neco a kernel to zpracuje.\nnapiste \"end\" pro zastaveni procesoru.\n> ");

/*	kprint(string.str());
	kprint("\n");
	string.push_back('1');
	kprint(string.str());
	kprint("\n"); */
}

void uzivatelsky_prikaz(char prikaz[]) {
	if (strcmp(prikaz, "end") == 0 || strcmp(prikaz, "\\q") == 0) {
//		kprint("Zastavuji processor.", BARVA_MODRA, BARVA_ZELENA);
		exit(1);
	}
	else if (strcmp(prikaz, "test") == 0) {
		kprint("test");
	}
	else if (strcmp(prikaz, "print") == 0) {
		kprint("\n");
		kprint(hex_toa(hex));
		kprint("\n");
	}
	else if (strcmp(prikaz, "cas") == 0) {
		kprint("runtime: ");
		kprint(itoa(cas));
		kprint(" ms");
	}
	else if (strcmp(prikaz, "page") == 0) {
		uint32_t fyzicka_adresa;
		uint32_t page = kmalloc(1000, 1, &fyzicka_adresa);

		char page_str[16] = "";
		page_str = hex2a(page);
		char fyzicka_adresa_str[16] = "";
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
}
