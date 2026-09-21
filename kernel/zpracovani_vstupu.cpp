#include "../kernel/zpracovani_vstupu.hpp"

#include "../stdlib/string.hpp" // TODO

uint8_t mod_klavesy = 0;
uint8_t input_mody = 0;
char input_buffer[STRING_MAX_SIZE] = {};

void zpracovat_vstup_normalni(const uint8_t scancode) {
	if (scancode >= 0x80) {
				if (scancode == L_CTRL_SC	+0x80) { mod_klavesy &=	~(1 << L_CTRL);}
		else	if (scancode == L_SHIFT_SC	+0x80) { mod_klavesy &=	~(1 << L_SHIFT);}
		else	if (scancode == R_SHIFT_SC	+0x80) { mod_klavesy &=	~(1 << R_SHIFT);}
		else	if (scancode == ALT_SC		+0x80) { mod_klavesy &=	~(1 << L_ALT);}
	}
	else if (scancode >= POCET_KLAVES) {
				if (scancode == CAPSLCK_SC	) { mod_klavesy ^= (1 << CAPSLCK);} // toggle
		else	if (scancode == NUMLCK_SC	) { mod_klavesy ^= (1 << NUMLCK);} // toggle
	}
	else if (sc_ascii[scancode] == '\0') {
				if (scancode == L_CTRL_SC	) { mod_klavesy |= (1 << L_CTRL);}
		else	if (scancode == L_SHIFT_SC	) { mod_klavesy |= (1 << L_SHIFT);}
		else	if (scancode == R_SHIFT_SC	) { mod_klavesy |= (1 << R_SHIFT);}
		else	if (scancode == ALT_SC		) { mod_klavesy |= (1 << L_ALT);}
	}

	kprint_at(bin2a(mod_klavesy), 4, 70);

	if (scancode == ENTER_SC) {
		if (input_mody & (1 << BEZICI_CIN)) {
			kprint('\n');
			input_mody &= ~(1 << BEZICI_CIN);
		}
		else if (!(input_mody & (1 << BEZICI_PRIKAZ))) {
			kprint('\n');
			uzivatelsky_prikaz(input_buffer);
		}
		input_buffer[0] = '\0';

		return;
	}
	else if (scancode == BACKSPACE_SC) {
		if (strlen(input_buffer) > 0) {
			if (mod_klavesy & (1 << L_CTRL)) {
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
	else if (sc_ascii[scancode] != '\0') {
//		char ch = sc_ascii[scancode];
		char znak;
		if ((mod_klavesy & (1 << L_SHIFT)) | (mod_klavesy & (1 << R_SHIFT)) | (mod_klavesy & (1 << CAPSLCK))) { znak = sc_ascii2[scancode];}
		else { znak = sc_ascii[scancode];}

		push_back_ch(input_buffer, znak);
		if (!((input_mody >> EXTENDED_KLAVESNICE) & 1)) {
			kprint(znak);
		}
	}
//	kprint_at(bin2a(mod_klavesy), 4, 70);
}

void zpracovat_vstup_extended(const uint8_t scancode) {
	if (scancode > POCET_KLAVES) {
		if (scancode < 0x80) {
					if (scancode == L_SUPER_SC	) { mod_klavesy |= (1 << SUPER);}
			else	if (scancode == R_SUPER_SC	) { mod_klavesy |= (1 << SUPER);}
		}
		else {
					if (scancode == L_SUPER_SC	+0x80) { mod_klavesy &= ~(1 << SUPER);}
			else	if (scancode == R_SUPER_SC	+0x80) { mod_klavesy &= ~(1 << SUPER);}
		}
		kprint_at(bin2a(mod_klavesy), 4, 70);
	}
	if (scancode < 0x80) {
		if (scancode == ALT_SC) { mod_klavesy |= (1 << R_ALT);}
	}
	else {
		if (scancode == ALT_SC	+0x80) { mod_klavesy &= ~(1 << R_ALT);}
	}
	kprint_at(bin2a(mod_klavesy), 4, 70);

	if (scancode == 0x50) {
//		kprint("DOLU");
	}
	return;
}

void zpracovat_vstup(const uint8_t scancode) {
	kprint_at("    ", 2, 70);
	if (scancode == 0xE0) {
		kprint_at("E0", 2, 70);
		input_mody |= (1 << EXTENDED_KLAVESNICE);
		return;
	}
//	if (scancode < 0x80) {
		kprint_at("sc:     ", 3, 70);
		kprint_at(hex2a(scancode), 3, 74);
//	}
	if (input_mody & (1 << EXTENDED_KLAVESNICE)) {
		input_mody &= ~(1 << EXTENDED_KLAVESNICE);
		zpracovat_vstup_extended(scancode);
		return;
	}
	zpracovat_vstup_normalni(scancode);
}
