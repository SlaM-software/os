#pragma once

#include "../stdlib/int.hpp"
#include "../stdlib/bitset.hpp"
#include "../stdlib/unused.hpp"

#define PAGE_SIZE 0x100
#define POCET_ALOKOVATELNYCH_STRAN 0x1000

// extern uint32_t _kernel_end;
// extern uint32_t adresa_volne_pameti;

void init_pamet();

void copy_pamet(const uint8_t *zdroj, uint8_t *cil, const unsigned int pocet_bajtu);
void set_pamet(const uint8_t *cil, const uint8_t hodnota, const uint32_t pocet_bajtu);

uint32_t kmalloc(uint32_t velikost, bool zarovnat = 0, uint32_t* fyzicka_adresa = nullptr);
