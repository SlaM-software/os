#pragma once

#include "../drivery/rozlozeni_klaves.hpp"
#include "../stdlib/int.hpp"
#include "../stdlib/stdlib.hpp"
#include "../cpu/porty.hpp"
#include "../cpu/isr.hpp"
#include "../drivery/obrazovka.hpp"
#include "../stdlib/string.hpp"
#include "../stdlib/unused.hpp"
#include "../kernel/kernel.hpp"
#include "../kernel/zpracovani_vstupu.hpp"

void init_klavesnici();
const char* sc2a(uint8_t scancode);
