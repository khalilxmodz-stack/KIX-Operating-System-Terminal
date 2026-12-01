CXX      := g++
CC       := gcc
LD       := ld

BUILD    := build
KERNEL   := $(BUILD)/kernel.elf

CPPFLAGS := -Iinclude -Ikernel
CXXFLAGS := -std=c++20 -O2 -Wall -Wextra -Werror \
            -ffreestanding -fno-exceptions -fno-rtti \
            -fno-stack-protector -fno-pic -fno-pie \
            -fno-threadsafe-statics -fno-use-cxa-atexit \
            -fno-asynchronous-unwind-tables -fno-unwind-tables \
            -fno-builtin -m64 -mcmodel=kernel -mno-red-zone \
            -mgeneral-regs-only
ASFLAGS  := -m64 -ffreestanding -fno-pic -fno-pie -mno-red-zone
LDFLAGS  := -nostdlib -z max-page-size=0x1000 -T linker.ld

CPP_SOURCES := \
    kernel/main.cpp \
    kernel/core/kernel.cpp \
    kernel/serial.cpp \
    kernel/panic.cpp \
    kernel/arch/x86_64/gdt.cpp \
    kernel/arch/x86_64/idt.cpp

ASM_SOURCES := \
    kernel/arch/x86_64/gdt_flush.S \
    kernel/arch/x86_64/idt_load.S \
    kernel/arch/x86_64/isr_stubs.S

OBJECTS := $(patsubst %.cpp,$(BUILD)/%.o,$(CPP_SOURCES)) \
           $(patsubst %.S,$(BUILD)/%.o,$(ASM_SOURCES))

.PHONY: all clean check

all: $(KERNEL)

$(KERNEL): $(OBJECTS) linker.ld
	$(LD) $(LDFLAGS) -o $@ $(OBJECTS)
	@echo "Built $@"
	@file $@

$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(BUILD)/%.o: %.S
	@mkdir -p $(dir $@)
	$(CC) $(ASFLAGS) -c $< -o $@

check: $(KERNEL)
	@! nm -u $(KERNEL) | grep .
	@readelf -h $(KERNEL) | grep -q 'Advanced Micro Devices X86-64'
	@echo "Kernel ELF checks passed."

clean:
	rm -rf $(BUILD)
