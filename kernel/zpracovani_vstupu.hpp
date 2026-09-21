#pragma once

#include "../stdlib/string.hpp"
#include "../drivery/rozlozeni_klaves.hpp"
#include "../kernel/uzivatelsky_prikaz.hpp"

#define L_CTRL 0
#define L_SHIFT 1
#define R_SHIFT 2
#define L_ALT 3
#define R_ALT 4
#define CAPSLCK 5
#define NUMLCK 6
#define SUPER 7

extern uint8_t mod_klavesy;
/* bity (od zadu):
 * 1: L_CTRL
 * 2: L_SHIFT
 * 3: R_SHIFT
 * 4: L_ALT
 * 5: R_ALT
 * 6: CAPSLCK
 * 7: NUMLCK
 * 8: SUPER
 */

#define BEZICI_PRIKAZ 0
#define BEZICI_CIN 1
#define PRINT_FEEDBACK 2
#define EXTENDED_KLAVESNICE 3

extern uint8_t input_mody;
/* bity (od zadu):
 *	1: bezici prikaz
 *	2: bezici cin
 *	3: print feedback
 *	4: extended klavesnice
 *	rezervováno {
 *
 *
 *	}
 */

extern char input_buffer[STRING_MAX_SIZE];

void zpracovat_vstup(const uint8_t scancode);
