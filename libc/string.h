#pragma once

#include "../libc/int.h"
#include "../drivery/obrazovka.h"

#define STRING_MAX_SIZE 256
extern const char CHYBA_CHAR;

namespace std {
	struct string {
		char c_str[STRING_MAX_SIZE];
		uint8_t delka;

		string(const char str_set[] = {}) {
			set(str_set);
		}

		operator char*() { return c_str;}
		operator const char*() const { return c_str;}

		void operator+=(const char str[]) { append(str);}
		void operator+=(const char ch) { push_back(ch);}

		void operator<<(const char str[]) { append(str);}
		void operator<<(const char ch) { push_back(ch);}

		char& operator[](uint8_t pozice) { return at(pozice);}
		const char& operator[](uint8_t pozice) const { return at(pozice);}

//		char* str();
		void set(const char str_set[]);
		char& at(uint8_t pozice);
		const char& at(uint8_t pozice) const;
		void push_back(const char ch);
		void append(const char str[]);
		uint8_t size();
	};

	uint8_t strlen(const char string[]);
}

char* i2a(const int cislo_vstup, char string[] = {});
char* bin2a(const uint8_t cislo_vstup, char string[] = {});
char* hex2a(const uint8_t cislo_vstup, char string[] = {});
int a2i(const char string[], int cislo = 0);
char* str_rev(char string[] = {});
uint8_t strlen(const char string[]);
uint8_t strcmp(const char string1[], const char string2[]);
char* push_back_ch(char string[], const char ch);
char* pop_back_str(char string[]);
char* str_set(const char set_str[], char org_str[]);
