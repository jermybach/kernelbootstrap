#include <kernel/cpu.h>
#include <stdio.h>

int i = 0;
void isr_handler(struct regs_s regs)
{
	printf("Interrupt: %d\n", regs.int_no);
	printf("Lol this is an unrecoverable error.  Time to kill all procs and orphan all children.");

	asm volatile("cli");
	asm volatile("hlt");
}
