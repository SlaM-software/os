#include "../stdlib/stdlib.h"

void exit(const bool print_exit) {
//	volatile uint8_t* vga = (uint8_t*)0xb8000;

	if (print_exit == 1) {
		kprint_at("Zastavuji CPU.", MAX_RADKU /2 +1, MAX_SLOUPCU /2 -7, BARVA_ZELENA, BARVA_RUDA);
/*		const char* zprava = "Zastavuji CPU.";
		for (uint8_t i = 0; zprava[i] != '\0'; i++) {
			vga[2*i] = zprava[i];
			vga[2*i +1] = 0x4f;
		} */
	}
	asm volatile("cli; hlt");
}
