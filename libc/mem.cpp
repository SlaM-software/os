#include "../libc/mem.h"

extern uint32_t _kernel_end;
uint32_t adresa_volne_pameti = (uint32_t)&_kernel_end;

void copy_pamet(const uint8_t *zdroj, uint8_t *cil, const uint32_t pocet_bajtu) {
	for (uint32_t i = 0; i < pocet_bajtu; i++) {
		*(cil + i) = *(zdroj + i);
	}
}

void set_pamet(const uint8_t *cil, const uint8_t hodnota, const uint32_t pocet_bajtu) {
//	uint8_t *ukazatel = (uint8_t *)cil;
	for (uint8_t *ukazatel = (uint8_t *)cil; (*ukazatel - *cil) < (uint8_t)pocet_bajtu;) {
			*ukazatel++ = hodnota;
	}
}

uint32_t kmalloc(const uint32_t velikost, const bool zarovnat, uint32_t *fyzicka_adresa) {
	uint8_t pocet_stran = std::ceil(float(velikost / PAGE_SIZE));

	if (zarovnat == 1 && (adresa_volne_pameti & 0xFFFFF000)) {
		adresa_volne_pameti &= 0xFFFFF000;
		adresa_volne_pameti += pocet_stran * PAGE_SIZE; // page size
	}

	if (fyzicka_adresa) { *fyzicka_adresa = adresa_volne_pameti;}

	uint32_t ptr_na_data = adresa_volne_pameti;
	adresa_volne_pameti += velikost;

	return ptr_na_data;
}
