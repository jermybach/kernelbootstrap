#include <string.h>
#include <stddef.h>
#include <stdint.h>

void* memmove(void* destination, const void* source, size_t num)
{
	uint8_t buffer[num];

	for (int i = 0; i < num; i++)
		buffer[i] = ((uint8_t*)source)[i];
	
	for (int i = 0; i < num; i++)
		((uint8_t*)destination)[i] = ((uint8_t*)buffer[i]);
}
