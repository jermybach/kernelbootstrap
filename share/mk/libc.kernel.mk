INCLUDE+= -I$(ROOT_DIR)/lib/libc/include -D__UPOLYMER_KERNEL__=1

SRC_LIBC_KERNEL_C=$(wildcard $(ROOT_DIR)/lib/libc/src/*.c)
OBJ_LIBC_KERNEL_C=$(addprefix $(OBJ_DIR)/libc_kernel/, $(notdir $(SRC_LIBC_KERNEL_C:.c=.o)))

$(OBJ_DIR)/libc_kernel/%.o: $(ROOT_DIR)/lib/libc/src/%.c
	$(CC) $(INCLUDE) $(KERNEL_CC_FLAGS) -c -o $@ $^

libc-kernel_prebuild:
libc-kernel: $(OBJ_LIBC_KERNEL_C)