section .text
global gdt_flush
extern GDT_PTR
gdt_flush:
	lgdt [GDT_PTR]
	mov ax, 0x10      ; 0x10 is the offset in the GDT to our data segment
	mov ds, ax
	mov es, ax
	mov fs, ax
	mov gs, ax
	mov ss, ax
	jmp 0x08:flush2   ; 0x08 is the offset to our code segment: Far jump!
flush2:
	ret