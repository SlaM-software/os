#include "../libc/mem.h"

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
