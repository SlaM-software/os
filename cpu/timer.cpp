#include "timer.hpp"

uint64_t volatile cas = 0;
static float tick_ms = 1;

static void timer_callback(registry_t registry) {
	cas += tick_ms;

	// TODO
/*	uint8_t size = 0;
	for (uint8_t i = 0; cas_ascii[i] != '\0' && i < 255; i++) {
		size++;
	}
	kprint_at("ms", 0, 73 + size); */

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
