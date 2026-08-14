#include "../libc/zpracovani_vstupu.h"

uint8_t mod_klavesy = 0;
uint8_t input_mody = 0;
char input_buffer[STRING_MAX_SIZE] = {};

void zpracovat_vstup(const uint8_t scancode) {
	/*
		implementovat check na enter atd.
	*/
	if (scancode >= POCET_KLAVES) { return;}
	if (scancode == ENTER_SC) {
		if (input_mody & 2) {
			kprint('\n');
			input_mody &= ~2;
		}
		else if (input_mody & ~1) {
			kprint('\n');
			uzivatelsky_prikaz(input_buffer);
		}
		input_buffer[0] = '\0';

		return;
	}
	else if (scancode == BACKSPACE_SC) {
		if (strlen(input_buffer) > 0) {
			pop_back_str(input_buffer);
			kprint('\b');
		}
	}
	else if (sc_ascii[scancode] == '\0') {
			 if (scancode == L_CTRL_SC	) { mod_klavesy |= 	1;}
		else if (scancode == L_SHIFT_SC	) { mod_klavesy |= 	2;}
		else if (scancode == R_SHIFT_SC	) { mod_klavesy |= 	4;}
		else if (scancode == L_ALT_SC	) { mod_klavesy |= 	8;}
		else if (scancode == CAPSLCK_SC	) { mod_klavesy ^= 16;} // toggle
		else if (scancode == NUMLCK_SC	) { mod_klavesy ^= 32;} // toggle
		else if (scancode == SUPER_SC	) { mod_klavesy |= 64;}

		else if (scancode == L_CTRL_SC	+0x80) { mod_klavesy &=  ~1;}
		else if (scancode == L_SHIFT_SC	+0x80) { mod_klavesy &=  ~2;}
		else if (scancode == R_SHIFT_SC	+0x80) { mod_klavesy &=  ~4;}
		else if (scancode == L_ALT_SC	+0x80) { mod_klavesy &=  ~8;}
		else if (scancode == SUPER_SC	+0x80) { mod_klavesy &= ~64;}
	}
	else {
		char ch = sc_ascii[scancode];

		push_back_ch(input_buffer, ch);
		if (!(input_mody & 4)) {
			kprint(ch);
		}
	}
}
