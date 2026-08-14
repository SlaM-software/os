#pragma once

#include "../libc/string.h"

extern static uint8_t input_mody;
/* bity (od zadu):
 *	1: bezici prikaz
 *	2: bezici cin
 *	3: pole pro heslo
 *	rezervováno {
 *
 *
 *
 *	}
 */
extern static char input_buffer[MAX_STRING_SIZE];

void zpracovat_vstup(const char ch);
