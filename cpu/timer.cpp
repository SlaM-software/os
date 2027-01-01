#include "timer.hpp"

uint64_t volatile cas = 0;
static uint32_t tick_ms = 1;

static void timer_callback(registry_t registry) {
	cas += tick_ms;

/*	static uint32_t pocet = 0;
	pocet++;
	if (pocet % 50 == 0) {          // každých 50 interruptů
		kprint(".");
	}
*/
	// TODO
/*	uint8_t size = 0;
	char cas_ascii[9];
	i2a(aktualni_cas(), cas_ascii);
	kprint_at("        ", 2, 72);
	kprint_at(cas_ascii, 2, 72);
	for (uint8_t i = 0; cas_ascii[i] != '\0' && i < 255; i++) {
		size++;
	}
	kprint_at("ms", 2, 73 + size);
*/
	UNUSED(registry);
}

void init_timer(uint32_t frekvence_Hz) {
	tick_ms = 1000 / frekvence_Hz;

	registrovat_interrupt_handler(IRQ0, timer_callback);

	// ziskat programmable interval timer (PIT) hodnotu: hardware ma konstantnich 11931816666 Hz
	uint32_t delitel = 1193181 / frekvence_Hz;
	uint8_t low = (uint8_t)(delitel & 0xFF);
	uint8_t high = (uint8_t)((delitel >> 8) & 0xFF);

	// poslat prikaz
	port_byte_out(0x43, 0x36); // prikazovy port
	port_byte_out(0x40, low);
	port_byte_out(0x40, high);
}
/*
void sleep(uint64_t sleep_cas) {
	uint64_t start = aktualni_cas();
	uint64_t cil = start +sleep_cas;

	kprint("sleep start = ");
	kprint(i2a(start));
	kprint("\ncil = ");
	kprint(i2a(cil));
	kprint('\n');

	uint64_t posledni = start;
	while (aktualni_cas() < cil) {
		uint64_t ted = aktualni_cas();
		if (ted != posledni) {
			kprint(i2a(ted));
			kprint(' ');
			posledni = ted;
		}
	}

	kprint("sleep end = ");
	kprint(i2a(cas));
	kprint('\n');

	return;
}
*/
