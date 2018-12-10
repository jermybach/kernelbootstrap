#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

#ifdef __UPOLYMER_KERNEL__
#include <kernel/vga.h>

void printf(const char* fmt, ...)
{
	va_list args;
	va_start(args, fmt);

	while(fmt[0] != 0)
	{
		if (fmt[0] == '%')
		{
			if (fmt[1] == '%')
			{
				kernel_vga_putchar('%');
				fmt += 2;
			}
			else if (fmt[1] == 'd')
			{
				char* tmp = itoa(va_arg(args, int), 0, 10);
				kernel_vga_puts(tmp);
				fmt += 2;
			}
			else if (fmt[1] == 'x')
			{
				char* tmp = itoa(va_arg(args, int), 0, 16);
				kernel_vga_puts("0x");
				kernel_vga_puts(tmp);
				fmt += 2;
			}
			else if (fmt[1] == 'c')
			{
				char tmp = va_arg(args, char);
				kernel_vga_putchar(tmp);
				fmt += 2;
			}
			else if (fmt[1] == 's')
			{
				char* tmp = va_arg(args, char*);
				kernel_vga_puts(tmp);
				fmt += 2;
			}
		} else {
			kernel_vga_putchar(fmt[0]);
			fmt++;
		}
	}

	va_end(args);
}
#endif