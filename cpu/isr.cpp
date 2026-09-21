#include "../cpu/isr.hpp"

isr_t interrupt_handlers[256];

#define FREKVENCE 50

void isr_install() {
	set_idt_branu(0, (uint32_t)isr0);
	set_idt_branu(1, (uint32_t)isr1);
	set_idt_branu(2, (uint32_t)isr2);
	set_idt_branu(3, (uint32_t)isr3);
	set_idt_branu(4, (uint32_t)isr4);
	set_idt_branu(5, (uint32_t)isr5);
	set_idt_branu(6, (uint32_t)isr6);
	set_idt_branu(7, (uint32_t)isr7);
	set_idt_branu(8, (uint32_t)isr8);
	set_idt_branu(9, (uint32_t)isr9);
	set_idt_branu(10, (uint32_t)isr10);
	set_idt_branu(11, (uint32_t)isr11);
	set_idt_branu(12, (uint32_t)isr12);
	set_idt_branu(13, (uint32_t)isr13);
	set_idt_branu(14, (uint32_t)isr14);
	set_idt_branu(15, (uint32_t)isr15);
	set_idt_branu(16, (uint32_t)isr16);
	set_idt_branu(17, (uint32_t)isr17);
	set_idt_branu(18, (uint32_t)isr18);
	set_idt_branu(19, (uint32_t)isr19);
	set_idt_branu(20, (uint32_t)isr20);
	set_idt_branu(21, (uint32_t)isr21);
	set_idt_branu(22, (uint32_t)isr22);
	set_idt_branu(23, (uint32_t)isr23);
	set_idt_branu(24, (uint32_t)isr24);
	set_idt_branu(25, (uint32_t)isr25);
	set_idt_branu(26, (uint32_t)isr26);
	set_idt_branu(27, (uint32_t)isr27);
	set_idt_branu(28, (uint32_t)isr28);
	set_idt_branu(29, (uint32_t)isr29);
	set_idt_branu(30, (uint32_t)isr30);
	set_idt_branu(31, (uint32_t)isr31);

	// Remap PIC
	port_byte_out(0x20, 0x11);
	port_byte_out(0xA0, 0x11);
	port_byte_out(0x21, 0x20);
	port_byte_out(0xA1, 0x28);
	port_byte_out(0x21, 0x04);
	port_byte_out(0xA1, 0x02);
	port_byte_out(0x21, 0x01);
	port_byte_out(0xA1, 0x01);
	port_byte_out(0x21, 0x0);
	port_byte_out(0xA1, 0x0);

	// instalovani IRQ
	set_idt_branu(32, (uint32_t)irq0);
	set_idt_branu(33, (uint32_t)irq1);
	set_idt_branu(34, (uint32_t)irq2);
	set_idt_branu(35, (uint32_t)irq3);
	set_idt_branu(36, (uint32_t)irq4);
	set_idt_branu(37, (uint32_t)irq5);
	set_idt_branu(38, (uint32_t)irq6);
	set_idt_branu(39, (uint32_t)irq7);
	set_idt_branu(40, (uint32_t)irq8);
	set_idt_branu(41, (uint32_t)irq9);
	set_idt_branu(42, (uint32_t)irq10);
	set_idt_branu(43, (uint32_t)irq11);
	set_idt_branu(44, (uint32_t)irq12);
	set_idt_branu(45, (uint32_t)irq13);
	set_idt_branu(46, (uint32_t)irq14);
	set_idt_branu(47, (uint32_t)irq15);

	set_idt(); // nacist v ASM
}

const char *vyjimky_zpravy[] = {
	"Deleni Nulou",
	"Debug",
	"Non Maskable Interrupt",
	"BreakPoint",
	"Into Detected Overflow",
	"Mimo Hranice (Out of Bounds)",
	"Invalidni OpCode",
	"Zadny Coprocessor",

	"Double chyba",
	"Coprocessor Segment Overrun",
	"Spatny TSS",
	"Segment neexistuje (not present)",
	"Chyba Stacku",
	"Generalni chyba Protekce",
	"Page fault",
	"Neznamy Interrupt",

	"Chyba Coprocessoru",
	"Alignment Check",
	"Machine check",
	"Rezervovano",
	"Rezervovano",
	"Rezervovano",
	"Rezervovano",
	"Rezervovano",

	"Rezervovano",
	"Rezervovano",
	"Rezervovano",
	"Rezervovano",
	"Rezervovano",
	"Rezervovano",
	"Rezervovano",
	"Rezervovano"
};

void irq_install() {
	// povolit interrupty
	asm volatile("sti");
	// IRQ0: timer
	init_timer(FREKVENCE);
	// IRQ1: klavesnice
	init_klavesnici();
}

void isr_handler(registry_t registry) {
	kprint("Prijat interrupt: ");
//	char string[3];
//	i2a(registry.int_no, string);
	kprint(i2a(registry.int_no));
	kprint('\n');
	kprint(vyjimky_zpravy[registry.int_no]);
	kprint('\n');
}

void registrovat_interrupt_handler(uint8_t n, isr_t handler) {
	interrupt_handlers[n] = handler;
}

void irq_handler(registry_t registry) {
	// Po kazdem interruptu je nutne poslat EOI do PICu, jinak by neposlaly dalsi interrupt
	if (registry.int_no >= 40) { port_byte_out(0xA0, 0x20);} //otrok
	port_byte_out(0x20, 0x20); // otrokar

	if (interrupt_handlers[registry.int_no] != 0) {
		isr_t handler = interrupt_handlers[registry.int_no];
		handler(registry);
	}
}
