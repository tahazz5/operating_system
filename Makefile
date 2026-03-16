CXX := g++
AS := nasm
LD := ld

CXXFLAGS := -m32 -std=c++17 -ffreestanding -fno-exceptions -fno-rtti -fno-stack-protector -Wall -Wextra -Iinclude
ASFLAGS := -f elf32
LDFLAGS := -m elf_i386 -T linker.ld -nostdlib

BUILD_DIR := build
KERNEL := $(BUILD_DIR)/kernel.elf
OBJS := $(BUILD_DIR)/boot.o $(BUILD_DIR)/kernel.o

.PHONY: all clean run

all: $(KERNEL)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/boot.o: src/boot.asm | $(BUILD_DIR)
	$(AS) $(ASFLAGS) $< -o $@

$(BUILD_DIR)/kernel.o: src/kernel.cpp include/vga.hpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(KERNEL): $(OBJS) linker.ld
	$(LD) $(LDFLAGS) $(OBJS) -o $@

run: $(KERNEL)
	qemu-system-i386 -kernel $(KERNEL)

clean:
	rm -rf $(BUILD_DIR)
