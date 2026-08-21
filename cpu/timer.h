#pragma once

#include "../stdlib/string.h"
#include "../drivery/obrazovka.h"
#include "../cpu/isr.h"
#include "../stdlib/unused.h"

extern volatile uint64_t cas;

void init_timer(uint32_t frekvence_Hz);
