#include "../drivery/klavesnice.h"

static char input_buffer[256] = {};
uint8_t mod_klavesy = 0;

static void klavesnice_callback(registry_t registry) {
	// PIC zanecha scancode na portu 0x60
	uint8_t scancode = port_byte_in(0x60);

//	kprint_at("   ", 4, 73);
//	kprint_at(i2a(scancode), 4, 73);
//	if (scancode >= POCET_KLAVES) { return;}
	if (scancode == BACKSPACE_SC) {
		if (strlen(input_buffer) > 0) {
			backspace_str(input_buffer);
			kprint_backspace();
		}
	}
	else if (scancode == ENTER_SC) {
		kprint("\n");
		uzivatelsky_prikaz(input_buffer); // v kernel.h

		input_buffer[0] = '\0';
	}
	else if (scancode == LCTRL) { mod_klavesy |= 1;}
	else if (scancode == LSHIFT) { mod_klavesy |= 2;}
	else if (scancode == RSHIFT) { mod_klavesy |= 4;}
	else if (scancode == LALT) { mod_klavesy |= 8;}
	else if (scancode == CAPSLCK) { mod_klavesy ^= 16;} // toggle
	else if (scancode == NUMLCK) { mod_klavesy ^= 32;} // toggle
	else if (scancode == SUPER) { mod_klavesy |= 64;}


	else if (scancode == LCTRL +0x80) { mod_klavesy &= ~1;}
	else if (scancode == LSHIFT +0x80) { mod_klavesy &= ~2;}
	else if (scancode == RSHIFT +0x80) { mod_klavesy &= ~4;}
	else if (scancode == LALT +0x80) { mod_klavesy &= ~8;}
	else if (scancode == SUPER +0x80) { mod_klavesy &= ~64;}

	else if ((mod_klavesy & 1) == 1) {
		if (sc_ascii[scancode] == 'd') {
			exit(1);
		}
	}

	else if (scancode < POCET_KLAVES) {
		char znak;
		if (mod_klavesy == 2) {
			znak = sc_ascii2[scancode];
		}
		else {
			znak = sc_ascii[scancode];
		}

//		char str[2] = {znak, '\0'};
		push_back_ch(input_buffer, znak);
		kprint(znak);
	}
	else if (scancode < 0x80) {
		kprint("scancode: ");
		kprint(i2a(scancode));
		kprint("\n");
	}

//	kprint_at("modk: ", 3, 67);
//	kprint_at(bin_toa(mod_klavesy), 3, 72);

	UNUSED(registry);
}

void init_klavesnici() {
	registrovat_interrupt_handler(IRQ1, klavesnice_callback);
}
