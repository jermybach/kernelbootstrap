#ifndef __STDARG_H
#define __STDARG_H

typedef __builtin_va_list 	va_list;
#define va_start(args, fmt) 	__builtin_va_start(args,fmt)
#define va_end(args) 		__builtin_va_end(args)
#define va_arg(args, type) 	__builtin_va_arg(args,type)

#endif