#include "obrazovka.hpp"

uint16_t globalni_offset = 0;

/* Private funkce: */
uint16_t get_kurzor_offset();
void set_kurzor_offset(uint16_t offset);
uint16_t print_char(const char ch, int8_t radek, int8_t sloupec, const uint8_t atribut = BARVA_VYCHOZI);
uint16_t print_char(const char ch, uint16_t offset, const uint8_t atribut = BARVA_VYCHOZI);
uint16_t get_offset(int8_t radek, int8_t sloupec);
int8_t get_offset_radek(uint16_t offset);
int8_t get_offset_sloupec(uint16_t offset);

/*
	Public kermnel funkce
*/
uint16_t kprint_at(const char *zprava, int8_t radek, int8_t sloupec, const uint8_t atribut_l, const uint8_t atribut_h) {
	uint16_t offset;

	if (radek >= 0 && sloupec >= 0) {
		offset = get_offset(radek, sloupec);
	}
	else {
		offset = get_kurzor_offset();
		radek = get_offset_radek(offset);
		sloupec = get_offset_sloupec(offset);
	}

	// loop pro kazdy char ch ve stringu
	for (uint8_t i = 0; zprava[i] != 0 && i < 255; i++) {
		offset = print_char(zprava[i], offset, (((atribut_h << 4) & 0xff) | atribut_l));
/*		// vypocitat radek a sloupec pro dalsi iteraci
		radek = get_offset_radek(offset);
		sloupec = get_offset_sloupec(offset);
*/	}
	return offset;
}

uint16_t kprint_at(const char ch, int8_t radek, int8_t sloupec, const uint8_t atribut_l, const uint8_t atribut_h) {
	uint16_t offset;

	if (radek >= 0 && sloupec >= 0) {
		offset = get_offset(radek, sloupec);
	}
	else {
		offset = get_kurzor_offset();
		radek = get_offset_radek(offset);
		sloupec = get_offset_sloupec(offset);
	}

	if (ch == '\b') {
		if (offset > 1) {
			offset -= 2;
			int8_t radek = get_offset_radek(offset);
			int8_t sloupec = get_offset_sloupec(offset);
			print_char(' ', radek, sloupec);
		}
	}
	else {
		offset = print_char(ch, radek, sloupec, (((atribut_h << 4) & 0xff) | atribut_l));
	}

	return offset;
}

void kprint(const char *zprava, const uint8_t atribut_l, const uint8_t atribut_h) {
	globalni_offset = kprint_at(zprava, -1, -1, atribut_l, atribut_h);
	set_kurzor_offset(globalni_offset);
}

void kprint(const char ch, const uint8_t atribut_l, const uint8_t atribut_h) {
	globalni_offset = kprint_at(ch, -1, -1, atribut_l, atribut_h);
	set_kurzor_offset(globalni_offset);
}

uint16_t kerase_back_at(uint8_t pocet_znaku, int8_t radek, int8_t sloupec) {
//	uint8_t *obrazovka = VIDEO_ADRESA;
	uint16_t offset;

	if (radek < 0 || sloupec < 0) {
		offset = get_kurzor_offset();
	}
	if (offset > pocet_znaku) {
		for (; pocet_znaku > 0; pocet_znaku--) {
			offset -= 2;
			radek = get_offset_radek(offset);
			sloupec = get_offset_sloupec(offset);
			print_char(' ', radek, sloupec);
/*			offset--;
			obrazovka[offset] = BARVA_VYCHOZI;
			offset--;
			obrazovka[offset] = ' '; */
		}
	}
	set_kurzor_offset(offset);

	return offset;
}

/*
	Private kernel funkce
*/

uint16_t print_char(const char ch, uint16_t offset, const uint8_t atribut) {
	uint8_t *obrazovka = VIDEO_ADRESA;

//	if (radek >= MAX_RADKU || sloupec >= MAX_SLOUPCU) {
	if (offset >= (2*	(MAX_RADKU *MAX_SLOUPCU))) {
		obrazovka[(2*	(MAX_RADKU *MAX_SLOUPCU)) -2] = 'E'; // 2*(MAX_RADKU)*(MAX_SLOUPCU) == dolni pravy roh obrazovky
		obrazovka[(2*	(MAX_RADKU *MAX_SLOUPCU)) -1] = BARVA_CHYBA; // (((CERVENA << 8) | BILA) & 0xff);

		obrazovka[		(MAX_RADKU *MAX_SLOUPCU) -2	] = 'E'; // MAX_RADKU*MAX_SLOUPCU == prostredek obrazovky
		obrazovka[		(MAX_RADKU *MAX_SLOUPCU) -1	] = BARVA_CHYBA; // (((CERVENA << 8) | BILA) & 0xff); // (vypis cerveneho E i doprostred obrazovky aby si ho uzivatel hned vsiml)

		return offset;
	}

	if (ch == '\n') {
/*		uint8_t radek = get_offset_radek(offset);
		offset = get_offset(radek+1, 0); */
		offset = get_offset((offset /(2* MAX_SLOUPCU)) +1, 0);
	}
	else {
		obrazovka[offset] = ch;
		obrazovka[offset+1] = atribut;

		offset += 2;
	}

	if (offset >= (2* MAX_RADKU *MAX_SLOUPCU)) {
/*		for (uint8_t i = 0; i < MAX_RADKU; i++) {
			copy_pamet(VIDEO_ADRESA + get_offset(i, 0), VIDEO_ADRESA + get_offset(i-1, 0), MAX_SLOUPCU * 2);
		}

		uint8_t* posledni_radka = VIDEO_ADRESA + get_offset(MAX_RADKU-1, 0);
		for (uint8_t i = 0; i < MAX_SLOUPCU * 2; i+=2) {
			posledni_radka[i] = ' ';
			posledni_radka[i+1] = BARVA_VYCHOZI;
		} */

		copy_pamet(VIDEO_ADRESA + (2* MAX_SLOUPCU), VIDEO_ADRESA, (2* MAX_RADKU * MAX_SLOUPCU));
/*		for (uint16_t i = 2* (POCET_PIXELU -MAX_SLOUPCU); i < (2* POCET_PIXELU); i+= 2) {
//			obrazovka[i		] = ' ';
			obrazovka[i +1	] = BARVA_VYCHOZI;
		}
*/
		offset -= (2* MAX_SLOUPCU);
	}

	return offset;
}

uint16_t print_char(const char ch, int8_t radek, int8_t sloupec, const uint8_t atribut) {
	uint16_t offset;

	if (radek > 0 && sloupec > 0) {
		offset = get_offset(radek, sloupec);
	}
	else {
//		offset = get_kurzor_offset();
		offset = globalni_offset;
	}

	offset = print_char(ch, offset, atribut);
	return offset;
}

uint16_t get_kurzor_offset() {
	port_byte_out(REG_OBRAZOVKA_CTRL, 14);
	uint16_t kurzor = (port_byte_in(REG_OBRAZOVKA_DATA) << 8);
	port_byte_out(REG_OBRAZOVKA_CTRL, 15);
	kurzor |= port_byte_in(REG_OBRAZOVKA_DATA);

	return (2* kurzor); // 2* protoze kazdy char ma i atribut
}

void set_kurzor_offset(uint16_t offset) {
	offset /= 2;

	port_byte_out(REG_OBRAZOVKA_CTRL, 14);
	port_byte_out(REG_OBRAZOVKA_DATA, (uint8_t)(offset >> 8));
	port_byte_out(REG_OBRAZOVKA_CTRL, 15);
	port_byte_out(REG_OBRAZOVKA_DATA, (uint8_t)(offset & 0xFF));
}

void init_obrazovky() {
	uint8_t *obrazovka = VIDEO_ADRESA;
	for (uint16_t i = 2* POCET_PIXELU; i < 2* (POCET_PIXELU +MAX_SLOUPCU); i+= 2) {
		obrazovka[i		] = ' ';
		obrazovka[i	+1	] = BARVA_VYCHOZI;
	}

	clear_obrazovky();
	kprint("> ");
}

void clear_obrazovky() {
	uint8_t *obrazovka = VIDEO_ADRESA;

	for (uint16_t i = 0; i < POCET_PIXELU; i++) {
		obrazovka[(2* i)	] = ' ';
		obrazovka[(2* i) +1	] = BARVA_VYCHOZI;
	}

	set_kurzor_offset(0);
	globalni_offset = 0;
}

inline uint16_t get_offset(int8_t radek, int8_t sloupec) {
	return 2*(radek*MAX_SLOUPCU+sloupec);
}

inline int8_t get_offset_radek(uint16_t offset) {
	return offset/(2*MAX_SLOUPCU);
}

inline int8_t get_offset_sloupec(uint16_t offset) {
	return (offset - (2* get_offset_radek(offset) *MAX_SLOUPCU)) /2;
}
