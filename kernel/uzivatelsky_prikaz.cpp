#include "../kernel/uzivatelsky_prikaz.h"

void uzivatelsky_prikaz(char prikaz[]) {
	input_mody |= 1;
	if (strcmp(prikaz, "end") == 0 || strcmp(prikaz, "\\q") == 0) {
		exit(1);
	}
	else if (strcmp(prikaz, "test") == 0) {
		kprint("test");
	}
	else if (strcmp(prikaz, "cas") == 0) {
		kprint("runtime: ");
		kprint(i2a(cas));
		kprint(" ms");
	}
	else if (strcmp(prikaz, "page") == 0) {
		uint32_t fyzicka_adresa;
		uint32_t page = kmalloc(1000, 1, &fyzicka_adresa);

		kprint("Page: ");
		kprint(hex2a(page));
		kprint(", fyzicka adresa: ");
		kprint(hex2a(fyzicka_adresa));
		kprint('\n');
	}
	else {
		kprint("prikaz, ktery jste zadal: ");
		kprint(prikaz);
	}

	kprint("\n> ");
	input_mody &= ~1;
}
