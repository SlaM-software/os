#pragma once

#include "../stdlib/string.hpp"
#include "../drivery/obrazovka.hpp"
#include "../cpu/isr.hpp"
#include "../stdlib/unused.hpp"

extern volatile uint64_t cas;

void init_timer(uint32_t frekvence_Hz);
