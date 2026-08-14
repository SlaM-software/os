#include "../libc/zpracovani_vstupu.h"

static uint8_t input_mody = 0;
static char input_buffer[MAX_STRING_SIZE] = {};

void zpracovat_vstup(const char ch) {
	/*
		implementovat check na enter atd.

	if (input_mody & 2) { soucast kontroly enteru
		input_mody &= ~2;
	}
	*/
	push_back_ch(buffer, ch);
	if (input_mody & ~4) {
		kprint(ch);
	}
}
