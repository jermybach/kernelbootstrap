
for i in range(0,32):
	print("extern void isr" + str(i) + "();")

for i in range(0,32):
	print("idt_set_gate(" + str(i) + ", (uint32_t)isr"+str(i)+", 0x08, 0x8E);")

for i in range(0,16):
	print("extern void irq" + str(i) + "();")

for i in range(0,16):
	print("idt_set_gate(" + str(32+i) + ", (uint32_t)irq"+str(i)+", 0x08, 0x8E);")

for i in range(0,16):
	print("IRQ	" + str(i) + "	" + str(i + 32))
