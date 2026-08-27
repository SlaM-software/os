#pragma once

#include "../stdlib/int.hpp"
#include "../cpu/typy.hpp"

// segment selectors
#define KERNEL_CS 0x08

typedef struct {
	uint16_t nizsi_offset; // nizsich 16 bitu adresy handler funkce
	uint16_t k_segment_selector;
	uint8_t vzdy0;
/*		Prvni bajt:
		bit 7: interrupt je aktivni
		bity 6-5: prava volajiciho (0=kernel...3=uzivatel)
		bit 4: nastaven na 0 pro interrupt brany
		bity 3-0: bity 1110 = dec(14) = 32 bitova interrupt brana
	*/
	uint8_t vlajky;
	uint16_t vyssi_offset; // vysich 16 bitu adresy handler funkce
} __attribute__((packed)) idt_brana_t;

// pointer na array s interrupt handlery
typedef struct {
	uint16_t limit;
	uint32_t base;
} __attribute__((packed)) idt_registry_t;

#define IDT_ENTRIES 256

extern idt_brana_t idt[IDT_ENTRIES];
extern idt_registry_t idt_reg;

// v idt.c
void set_idt_branu(int n, uint32_t handler);
void set_idt();
