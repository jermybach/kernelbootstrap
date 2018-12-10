###############################################################################
# FILE : kernel
# DESC : Contains build rules for compiling the monolithic boot kernel.
###############################################################################
#
# Modify global variables
#
INCLUDE+= -I$(ROOT_DIR)/kernel/include -D__UPOLYMER_KERNEL__=1

#
# include external build rules
#
include $(ROOT_DIR)/share/mk/libc.kernel.mk
include $(ROOT_DIR)/share/mk/kernel.i386.gen.mk

#
# set build sources
#
SRC_KERNEL_C=$(wildcard $(ROOT_DIR)/kernel/src/*.c)

ifeq ($(TARGET), i686)
SRC_KERNEL_C += $(wildcard $(ROOT_DIR)/kernel/i386/*.c)
SRC_KERNEL_LINKSCRIPT = $(ROOT_DIR)/kernel/i386/linker.ld
SRC_KERNEL_ASM += $(wildcard $(ROOT_DIR)/kernel/i386/*.asm)
endif

OBJ_KERNEL_C=$(addprefix $(OBJ_DIR)/kernel/, $(notdir $(SRC_KERNEL_C:.c=.o)))
OBJ_KERNEL_ASM=$(addprefix $(OBJ_DIR)/kernel/, $(notdir $(SRC_KERNEL_ASM:.asm=.o)))

$(OBJ_DIR)/kernel/%.o: $(ROOT_DIR)/kernel/*/%.c
	$(CC) $(INCLUDE) $(KERNEL_CC_FLAGS) -c -o $@ $^

$(OBJ_DIR)/kernel/%.o: $(ROOT_DIR)/kernel/i386/%.asm
	$(AS) $(KERNEL_ASM_FLAGS)  $^ -o $@

kernel: premake-kernel $(OBJ_KERNEL_C) $(OBJ_KERNEL_ASM) libc-kernel
	@$(CC) $(KERNEL_CC_FLAGS) -o upolymer.kernel -T $(SRC_KERNEL_LINKSCRIPT) $(OBJ_KERNEL_C) $(OBJ_KERNEL_ASM) $(OBJ_LIBC_KERNEL_C)
	@echo -e $(NOTICE)CC LINKING upolymer.kernel $(SRC_KERNEL_LINKSCRIPT)
	@echo -e $(UNNOTICE)FLAGS: $(KERNEL_CC_FLAGS)$(NC)
	@echo -e Finished linking upolymer.kernel$(NC)

premake-kernel:
	mkdir -p .obj/kernel
	mkdir -p .obj/libc_kernel