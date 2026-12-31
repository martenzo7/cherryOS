# 64-bit ARM cross compiler (sudo apt install gcc-aarch64-linux-gnu)
CROSS = aarch64-linux-gnu-
CC = $(CROSS)gcc
OBJCOPY = $(CROSS)objcopy

# Raspberry Pi 4
CPU = cortex-a72

# -mgeneral-regs-only: floating point is not set up yet
# -mstrict-align: unaligned accesses fault while the MMU is off
CFLAGS= -mcpu=$(CPU) -ffreestanding -fno-pie -mgeneral-regs-only -mstrict-align
# Stop gcc turning loops into calls to memset/memcpy
CSRCFLAGS= -O2 -Wall -Wextra -fno-tree-loop-distribute-patterns
LFLAGS= -ffreestanding -O2 -nostdlib -static -no-pie -Wl,--build-id=none

# Location of the files
KER_SRC = ../src/kernel
KER_HEAD = ../include
COMMON_SRC = ../src/common
OBJ_DIR = objects
KERSOURCES = $(wildcard $(KER_SRC)/*.c)
COMMONSOURCES = $(wildcard $(COMMON_SRC)/*.c)
ASMSOURCES = $(wildcard $(KER_SRC)/*.S)
OBJECTS = $(patsubst $(KER_SRC)/%.c, $(OBJ_DIR)/%.o, $(KERSOURCES))
OBJECTS += $(patsubst $(COMMON_SRC)/%.c, $(OBJ_DIR)/%.o, $(COMMONSOURCES))
OBJECTS += $(patsubst $(KER_SRC)/%.S, $(OBJ_DIR)/%.o, $(ASMSOURCES))
HEADERS = $(wildcard $(KER_HEAD)/*.h)

ELF_NAME=kernel8.elf
IMG_NAME=kernel8.img


.PHONY: build clean run

build: $(OBJECTS) $(HEADERS)
	$(CC) -T linker.ld -o $(ELF_NAME) $(LFLAGS) $(OBJECTS)
	$(OBJCOPY) -O binary $(ELF_NAME) $(IMG_NAME)

$(OBJ_DIR)/%.o: $(KER_SRC)/%.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -I$(KER_SRC) -I$(KER_HEAD) -c $< -o $@ $(CSRCFLAGS)

$(OBJ_DIR)/%.o: $(KER_SRC)/%.S
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -I$(KER_SRC) -c $< -o $@

$(OBJ_DIR)/%.o: $(COMMON_SRC)/%.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -I$(KER_SRC) -I$(KER_HEAD) -c $< -o $@ $(CSRCFLAGS)

clean:
	rm -rf $(OBJ_DIR)
	rm -f $(ELF_NAME) $(IMG_NAME)

run: build
	qemu-system-aarch64 -M raspi4b -nographic -kernel $(IMG_NAME)
