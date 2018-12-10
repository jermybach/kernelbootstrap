#include <stdlib.h>

/* 
Borrowed from: Robert Jan Schaper
	http://www.strudel.org.uk/itoa/
*/

char *  itoa ( int value, char * str, int base )
{
	if (str == 0) {
		static char buf[32] = {0};
		int i = 30;
		
		for(; value && i ; --i, value /= base)
			buf[i] = "0123456789ABCDEF"[value % base];
		return &buf[i+1];
	} else {
		int i = 30;
		
		for(; value && i ; --i, value /= base)
			str[i] = "0123456789ABCDEF"[value % base];
		return &str[i+1];
	}
}