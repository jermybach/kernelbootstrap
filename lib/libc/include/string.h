#ifndef __STRING_H
#define __STRING_H

#include <stddef.h>

int strlen(char* fmt);

void* memset(void* addr, int val, size_t len);
void* memmove(void* destination, const void* source, size_t num);

#endif//__STRING_H
