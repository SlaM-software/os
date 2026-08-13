#pragma once

#include "../libc/string.h"
#include "../drivery/obrazovka.h"
#include "../cpu/isr.h"
#include "../libc/unused.h"

extern volatile uint64_t cas;

void init_timer(uint32_t frekvence_Hz);
