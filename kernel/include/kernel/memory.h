#ifndef __KERNEL_MEMORY_H
#define __KERNEL_MEMORY_H

#include <stdint.h>
#include <stddef.h>
#include <kernel/cpu.h>

extern void KERNEL_HEAP_ALLOCATION_ADDRESS_START;
extern uint32_t HEAP_ADDR_PLACEMENT;
uint32_t kernel_malloc(uint32_t sz, uint8_t aligned, uint32_t* physAddress);

#define kmalloc(sz) kernel_malloc(sz, 0, 0)
#define kmalloc_a(sz) kernel_malloc(sz, 1, 0)
#define kmalloc_p(sz, phys) kernel_malloc(sz, 0, phys)
#define kmalloc_ap(sz, phys) kernel_malloc(sz, 1, phys)

void kernel_memory_init();

// paging stuff

struct page_s {
	uint32_t present : 1;
	uint32_t rw : 1;
	uint32_t user : 1;
	uint32_t accessed : 1;
	uint32_t dirty : 1;
	uint32_t unused : 7; // probably will use the 3 kernel bits for various purposes later on.
	uint32_t frame : 20;
};

struct page_table_s {
	struct page_s pages[1024];
};

struct page_directory_s {
	struct page_table_s *tables[1024];
	uint32_t physical_tables[1024];
	uint32_t physical_tables_address;
};

extern struct page_directory_s *kernel_directory;
extern struct page_directory_s *current_directory;

void kernel_memory_init();

#endif//__KERNEL_MEMORY_H