#pragma once

#include "../stdlib/string.hpp"
#include "../drivery/obrazovka.hpp"
#include "../cpu/isr.hpp"
#include "../stdlib/unused.hpp"

extern volatile uint64_t cas;

void init_timer(uint32_t frekvence_Hz);
// void sleep(uint64_t sleep_cas);

static inline uint64_t aktualni_cas() {
	return *(volatile uint64_t*)&cas;
}
