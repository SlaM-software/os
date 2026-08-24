#include "../kernel/uzivatelsky_prikaz.h"

extern uint32_t _kernel_end;

const char prompt[] = "> ";
const uint32_t cislo = 0xDEADBEEF;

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
		std::bitset<16> test_bs(0);

		kprint(hex2a(test_bs[0]));
		kprint('\n');

		test_bs.set(0);
		kprint(hex2a(test_bs[0]));
		kprint('\n');

		test_bs.flip(1);
		kprint(hex2a(test_bs[1]));
		kprint('\n');

/*		uint16_t index = test_bs.prvni(0);
		kprint(i2a(index));
		kprint('\n');
*/	}
	else {
		kprint("neznamy prikaz: ");
		kprint(prikaz);
	}

	kprint('\n');

	konec:
		kprint(prompt);
		input_mody &= ~1;
}
