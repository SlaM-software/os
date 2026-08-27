#include "../kernel/zpracovani_vstupu.hpp"

#include "../stdlib/string.hpp" // TODO

uint8_t mod_klavesy = 0;
uint8_t input_mody = 0;
char input_buffer[STRING_MAX_SIZE] = {};

/* void zpracovat_vstup(const uint8_t scancode) {
	if (scancode == 0xE0) {
		input_mody |= 128;
		return;
	}
	if (scancode < 0x80) {
		kprint_at("sc:     ", 3, 70);
		kprint_at(hex2a(scancode), 3, 74);
	}
} */

void zpracovat_vstup_normalni(const uint8_t scancode) {
	if (scancode >= 0x80) {
			 if (scancode == L_CTRL_SC	+0x80) { mod_klavesy &=  ~1;}
		else if (scancode == L_SHIFT_SC	+0x80) { mod_klavesy &=  ~2;}
		else if (scancode == R_SHIFT_SC	+0x80) { mod_klavesy &=  ~4;}
		else if (scancode == L_ALT_SC	+0x80) { mod_klavesy &=  ~8;}
		else if (scancode == SUPER_SC	+0x80) { mod_klavesy &= ~64;}
	}
	if (scancode == ENTER_SC) {
		if (input_mody & 2) {
			kprint('\n');
			input_mody &= ~2;
		}
		else if (!(input_mody & 1)) {
			kprint('\n');
			uzivatelsky_prikaz(input_buffer);
		}
		input_buffer[0] = '\0';

		return;
	}
	else if (scancode == BACKSPACE_SC) {
		if (strlen(input_buffer) > 0) {
			if (mod_klavesy & 1) {
				int16_t i = strlen(input_buffer) -1;
				while (input_buffer[i] != ' ' && i > 0) {
					i--;
				}
//				i++;
//				input_buffer[i] = '\0';
				kerase_back_at(strlen(input_buffer) -i, -1, -1);
				input_buffer[i] = '\0';
			}
			else {
				pop_back_str(input_buffer);
				kprint('\b');
			}
		}
	}
	else if (scancode >= POCET_KLAVES) { return;}
	else if (sc_ascii[scancode] == '\0') {
			 if (scancode == L_CTRL_SC	) { mod_klavesy |= 	1;}
		else if (scancode == L_SHIFT_SC	) { mod_klavesy |= 	2;}
		else if (scancode == R_SHIFT_SC	) { mod_klavesy |= 	4;}
		else if (scancode == L_ALT_SC	) { mod_klavesy |= 	8;}
		else if (scancode == CAPSLCK_SC	) { mod_klavesy ^= 16;} // toggle
		else if (scancode == NUMLCK_SC	) { mod_klavesy ^= 32;} // toggle
		else if (scancode == SUPER_SC	) { mod_klavesy |= 64;}

/*		else if (scancode == L_CTRL_SC	+0x80) { mod_klavesy &=  ~1;}
		else if (scancode == L_SHIFT_SC	+0x80) { mod_klavesy &=  ~2;}
		else if (scancode == R_SHIFT_SC	+0x80) { mod_klavesy &=  ~4;}
		else if (scancode == L_ALT_SC	+0x80) { mod_klavesy &=  ~8;}
		else if (scancode == SUPER_SC	+0x80) { mod_klavesy &= ~64;} */
	}
	else {
		char ch = sc_ascii[scancode];

		push_back_ch(input_buffer, ch);
		if (!(input_mody & 4)) {
			kprint(ch);
		}
	}
}

void zpracovat_vstup_extended(const uint8_t scancode) {
	if (scancode == 0x50) {
//		kprint("DOLU");
	}
	return;
}

void zpracovat_vstup(const uint8_t scancode) {
	if (scancode == 0xE0) {
		input_mody |= 8;
		return;
	}
	if (scancode < 0x80) {
		kprint_at("sc:     ", 3, 70);
		kprint_at(hex2a(scancode), 3, 74);
	}
	if (input_mody & 8) {
		input_mody &= ~8;
		zpracovat_vstup_extended(scancode);
		return;
	}
	zpracovat_vstup_normalni(scancode);
}
