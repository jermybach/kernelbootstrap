#include <string.h>
#include <stddef.h>
#include <stdint.h>

void* memset(void* addr, int val, size_t len)
{
	uint8_t* mem = (uint8_t*)addr;
	while (((usize_t)mem - (usize_t)addr) < len)
		(mem++)[0] = (uint8_t)val;
}
