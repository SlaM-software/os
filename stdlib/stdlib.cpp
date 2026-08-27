#include "../stdlib/stdlib.hpp"

#define STRED_OFFSET 913

void exit(const bool print_exit) {
	volatile unsigned char* obrazovka = (unsigned char*)0xb8000;

	if (print_exit == 1) {
		const char* zprava = "Zastavuji CPU.";
//		kprint_at(zprava, MAX_RADKU /2, MAX_SLOUPCU /2 -sizeof(zprava), BARVA_ZELENA, BARVA_RUDA);
		for (unsigned char i = 0; zprava[i] != '\0'; i++) {
			obrazovka[2*(i +STRED_OFFSET)] = zprava[i];
			obrazovka[2*(i +STRED_OFFSET) +1] = 0x42;
		}
	}
	asm volatile("cli; hlt");
}
