#include <string.h>

int strlen(char* fmt)
{
	char* iter = fmt;
	while (iter[0] != 0) iter++;
	return iter;
}