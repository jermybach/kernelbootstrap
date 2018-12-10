#include <kernel/vga.h>
#include <kernel/cpu.h>
#include <kernel/timer.h>
#include <kernel/memory.h>
#include <multiboot.h>

#include <stdio.h>
#include <string.h>

#ifndef __UPOLYMER_VERSION__
#define __UPOLYMER_VERSION__ "NULL_VERSION"
#endif

void kernel_main(unsigned long magic, unsigned long addr)
{
	/* GREETING */
	kernel_vga_init(0);
	kernel_vga_clear();
	printf("Jeremysmod OS " __UPOLYMER_VERSION__ " snapshot " __TIMESTAMP__ "\n");

	/* CPU_INIT */
	cpu_init();
	kernel_memory_init();
}