#pragma once

#include "../libc/int.h"
#include "../libc/math.h"

#define PAGE_SIZE 0x1000

void copy_pamet(const uint8_t *zdroj, uint8_t *cil, const unsigned int pocet_bajtu);
void set_pamet(const uint8_t *cil, const uint8_t hodnota, const uint32_t pocet_bajtu);

uint32_t kmalloc(uint32_t velikost, bool zarovnat, uint32_t* fyzicka_adresa);
