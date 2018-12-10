ROOT_DIR=$(shell pwd)
OBJ_DIR=$(ROOT_DIR)/.obj

TARGET=i686
CC=clang
AS=nasm

KERNEL_CC_FLAGS=--target=$(TARGET)-pc-none-elf -march=$(TARGET) \
	-ffreestanding -fno-builtin -nostdlib -nostdinc

KERNEL_ASM_FLAGS= -felf32

# <FunColorDecoration>
ERROR='\033[31;1;1m'
NOTICE='\033[33;1;1m'
UNNOTICE='\033[33;1;2m'
NC='\033[0m'
# </FunColorDecoration>

include $(ROOT_DIR)/share/mk/kernel.mk
include $(ROOT_DIR)/share/mk/test.mk

# Testing on host system(linux)
include $(ROOT_DIR)/share/mk/userspace.host.mk

INCLUDE+= -D__UPOLYMER_VERSION__=\"Alpha_1\"
all: preconf kernel
	@echo Done.

.PHONY: preconf
preconf:
	mkdir -p .obj/kernel
	mkdir -p .obj/libc_kernel
clean:
	rm -rdf $(OBJ_DIR)

iso:
	cp upolymer.kernel isodir/boot/upolymer.kernel
	grub-mkrescue -o upolymer.iso isodir