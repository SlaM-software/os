#pragma once

#include "../drivery/rozlozeni_klaves.h"
#include "../stdlib/int.h"
#include "../stdlib/stdlib.h"
#include "../cpu/porty.h"
#include "../cpu/isr.h"
#include "../drivery/obrazovka.h"
#include "../stdlib/string.h"
#include "../stdlib/unused.h"
#include "../kernel/kernel.h"
#include "../kernel/zpracovani_vstupu.h"

void init_klavesnici();
const char* sc2a(uint8_t scancode);
