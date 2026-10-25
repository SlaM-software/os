#pragma once

#include "../cpu/porty.hpp"
#include "../stdlib/mem.hpp"
#include "../stdlib/int.hpp"

#define VIDEO_ADRESA ((uint8_t*)0xb8000)
#define MAX_RADKU 25 // 25
#define MAX_SLOUPCU 80 // 80
#define POCET_PIXELU (MAX_RADKU * MAX_SLOUPCU)
#define BARVA_VYCHOZI (uint8_t)0x0f
#define BARVA_CHYBA (uint8_t)0xf4
#define BARVA_BILA (uint8_t)0xf
#define BARVA_CERNA (uint8_t)0x0
#define BARVA_RUDA (uint8_t)0x4
#define BARVA_ZELENA (uint8_t)0x2
#define BARVA_MODRA (uint8_t)0x1
#define BARVA_SEDA (uint8_t)0x7

/* I/O porty obrazovky */
#define REG_OBRAZOVKA_CTRL 0x3d4
#define REG_OBRAZOVKA_DATA 0x3d5

/* Public kernel funkce */
void init_obrazovky();
void clear_obrazovky();
uint16_t kprint_at(const char *zprava, int8_t radek, int8_t sloupec, const uint8_t atribut_l = BARVA_BILA, const uint8_t atribut_h = BARVA_CERNA);
uint16_t kprint_at(const char ch, int8_t radek, int8_t sloupec, const uint8_t atribut_l = BARVA_BILA, const uint8_t atribut_h = BARVA_CERNA);
void kprint(const char *zprava, const uint8_t atribut_l = BARVA_BILA, const uint8_t atribut_h = BARVA_CERNA);
void kprint(const char ch, const uint8_t atribut_l = BARVA_BILA, const uint8_t atribut_h = BARVA_CERNA);
uint16_t kerase_back_at(const uint8_t pocet_znaku, int8_t radek, int8_t sloupec);
