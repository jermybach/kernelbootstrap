#ifndef __KERNEL_CPU_H
#define __KERNEL_CPU_H

#include <stdint.h>
#define keeplayout __attribute__((packed))
void cpu_init();

struct gdt_entry {
	uint16_t limit_low;
	uint16_t base_low;
	uint8_t base_middle;
	uint8_t access;
	uint8_t gran;
	uint8_t base_high;
} keeplayout;

struct gdt_ptr {
	uint16_t limit;
	uint32_t base;
} keeplayout;

struct idt_entry
{
   uint16_t base_lo;             // The lower 16 bits of the address to jump to when this interrupt fires.
   uint16_t sel;                 // Kernel segment selector.
   uint8_t  always0;             // This must always be zero.
   uint8_t  flags;               // More flags. See documentation.
   uint16_t base_hi;             // The upper 16 bits of the address to jump to.
} keeplayout;

struct idt_ptr {
	uint16_t limit;
	uint32_t base;
} keeplayout;

struct regs_s
{
   uint32_t ds;                  // Data segment selector
   uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax; // Pushed by pusha.
   uint32_t int_no, err_code;    // Interrupt number and error code (if applicable)
   uint32_t eip, cs, eflags, useresp, ss; // Pushed by the processor automatically.
} keeplayout;

void outb(uint16_t port, uint8_t val);

uint8_t inb(uint16_t port);

#define IRQ0 32
#define IRQ1 33
#define IRQ2 34
#define IRQ3 35
#define IRQ4 36
#define IRQ5 37
#define IRQ6 38
#define IRQ7 39
#define IRQ8 40
#define IRQ9 41
#define IRQ10 42
#define IRQ11 43
#define IRQ12 44
#define IRQ13 45
#define IRQ14 46
#define IRQ15 47

typedef void (*isr_t)(struct regs_s);
void register_interrupt_handler(uint8_t n, isr_t handler);

extern isr_t interrupt_handlers[256];

#endif//__KERNEL_CPU_H