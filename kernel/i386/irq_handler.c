#include <kernel/cpu.h>
#include <stdio.h>

typedef void (*isr_t)(struct regs_s);
isr_t interrupt_handlers[256];

void register_interrupt_handler(uint8_t n, isr_t handler)
{
	interrupt_handlers[n] = handler;
}

void irq_handler(struct regs_s regs)
{	
	if (interrupt_handlers[regs.int_no] != 0)
	{
		isr_t handler = interrupt_handlers[regs.int_no];
		handler(regs);
	}

	if (regs.int_no >= 40)
	{
		// Reset signal to slave
		outb(0xA0, 0x20);
	}
	// reset signal to master
	outb(0x20,0x20);
}
