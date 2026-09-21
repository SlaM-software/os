#include "porty.hpp"

uint8_t port_byte_in(uint16_t port) {
	uint16_t vysledek;

	asm("in %%dx, %%al" : "=a" (vysledek) : "d" (port));

	return vysledek;
}

void port_byte_out(uint16_t port, uint8_t data) {
	asm volatile("out %%al, %%dx" : : "a" (data), "d" (port));
}

uint16_t port_word_in(uint16_t port) {
	uint16_t vysledek;

	asm("in %%dx, %%ax" : "=a" (vysledek) : "d" (port));

	return vysledek;
}

void port_word_out(uint16_t port, uint16_t data) {
	asm volatile("out %%ax, %%dx" : : "a" (data), "d" (port));
}
