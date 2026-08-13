#pragma once

#include "../libc/int.h"

void copy_pamet(const uint8_t *zdroj, uint8_t *cil, const unsigned int pocet_bajtu);
void set_pamet(const uint8_t *cil, const uint8_t hodnota, const uint32_t pocet_bajtu);
