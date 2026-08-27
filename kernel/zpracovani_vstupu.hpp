#pragma once

#include "../stdlib/string.hpp"
#include "../drivery/rozlozeni_klaves.hpp"
#include "../kernel/uzivatelsky_prikaz.hpp"

extern uint8_t mod_klavesy;
extern uint8_t input_mody;
/* bity (od zadu):
 *	1: bezici prikaz
 *	2: bezici cin
 *	3: pole pro heslo
 *	4: extended klavesnice
 *	rezervováno {
 *
 *
 *	}
 */
extern char input_buffer[STRING_MAX_SIZE];

void zpracovat_vstup(const uint8_t scancode);
