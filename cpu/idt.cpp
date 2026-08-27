#include "idt.hpp"

void set_idt_branu(int n, uint32_t handler) {
	idt[n].nizsi_offset = nizsich_16(handler);
	idt[n].k_segment_selector = KERNEL_CS;
	idt[n].vzdy0 = 0; // vzdy je 0
	idt[n].vlajky = 0x8E;
	idt[n].vyssi_offset = vyssich_16(handler);
}

void set_idt() {
	idt_reg.base = (uint32_t) &idt;
	idt_reg.limit = IDT_ENTRIES * sizeof(idt_brana_t) -1;
	asm volatile("lidtl (%0)" : : "r" (&idt_reg));
}

idt_brana_t idt[256];
idt_registry_t idt_reg;
