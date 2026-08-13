#include "../libc/string.h"

/* char* std::string::str() {
	return string;
} */

const char CHYBA_CHAR = '\0';

void std::string::set(const char str_set[]) {
	delka = 0;
	for (; str_set[delka] != '\0'; delka++) {
		c_str[delka] = str_set[delka];
	}
	c_str[delka] = '\0';
}

char& std::string::at(uint8_t pozice) {
	static char static_chyba_char = '\0';
	if (pozice < delka) {
		return c_str[pozice];
	}
	return static_chyba_char;
}

const char& std::string::at(uint8_t pozice) const {
	if (pozice < delka) {
		return c_str[pozice];
	}
	return CHYBA_CHAR;
}

void std::string::push_back(const char ch) {
	c_str[delka++] = ch;
	c_str[delka] = '\0';
}

void std::string::append(const char str[]) {
	for (uint8_t i = 0; str[i] != '\0'; i++, delka++) {
		c_str[delka] = str[i];
	}
	c_str[delka] = '\0';
}

uint8_t std::string::size() {
	return delka;
}

uint8_t std::strlen(const char str[]) {
	uint8_t delka = 0;
	while (str[delka] != '\0') {
		delka++;
	}
	return delka;
}

char* itoa(const int cislo_vstup, char string[]) {
	int i = 0, cislo;

	if (cislo_vstup < 0) {
		cislo = -cislo_vstup;
	}
	else {
		cislo = cislo_vstup;
	}
	do {
		string[i++] = (cislo % 10) + '0'; // '0' == 48
	} while ((cislo /= 10) > 0);

	if (cislo_vstup < 0) {
		string[i++] = '-';
	}

	string[i] = '\0';
	string = str_rev(string);

	return string;
}

char* bin_toa(const uint8_t cislo_vstup, char string[]) {
	uint8_t cislo = cislo_vstup, i = 0;
	do {
		string[i++] = (cislo % 2) + '0'; // '0' == 48
	} while ((cislo /= 2) > 0);

	while (i < 8) {
		string[i++] = '0';
	}

	string[i] = '\0';
	string = str_rev(string);

	return string;
}

char* hex_toa(const uint8_t cislo_vstup, char string[]) {
	uint8_t cislo = cislo_vstup, cislice, i = 0;
	do {
		cislice = cislo % 16;
		if (cislice < 10) {
			string[i++] = cislice + '0';
			continue;
		}
		string[i++] = cislice + 55; // 55 je 'A' -10
	} while ((cislo /= 16) > 0);

	string[i] = '\0';
	string = str_rev(string);

	return string;
}

int atoi(const char string[], int cislo) {
	uint8_t i = 0;
	if (string[0] == '-') {
		i++;
	}
	for (; string[i] != '\0'; i++) {
		if (string[i] > 47 && string[i] < 58) {
			cislo *= 10;
			cislo += (string[i] -48);
		}
		else {
			kprint("chyba! invalidni znak pri atoi\n");
		}
	}

	if (string[0] == '-') {	cislo = -cislo;}

	return cislo;
}

/*char* hextoa(const int cislo, char string[]) {
} */

char* str_rev(char string[]) {
	char ch;
	for (unsigned short i = 0, k = std::strlen(string) -1; i < k; i++, k--) {
		ch = string[i];
		string[i] = string[k];
		string[k] = ch;
	}

	return string;
}

int strlen(const char string[]) {
	int delka = 0;
	while (string[delka] != '\0') {
		delka++;
	}

	return delka;
}

// vraci 0 pokud jsou stringy  stejne, >0 znamena ze nejsou
int strcmp(const char string1[], const char string2[]) {
	uint8_t i = 0;
	for (; string1[i] == string2[i]; i++) {
		if (string1[i] == '\0') {
			return 0;
		}
	}
	return string1[i] - string2[i];
}

char* push_back_ch(char string[], const char ch) {
	const uint8_t delka = std::strlen(string);
	string[delka] = ch;
	string[delka+1] = '\0';

	return string;
}

char* backspace_str(char string[]) {
	const uint8_t delka = std::strlen(string);
	string[delka-1] = '\0';

	return string;
}
