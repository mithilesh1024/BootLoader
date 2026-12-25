BUILD_DIR := build
BOOT_DIR := boot

C_SOURCES := $(shell find kernel -name '*.c')
C_OBJECTS := $(patsubst %.c,$(BUILD_DIR)/%.o,$(C_SOURCES))

all: $(BUILD_DIR)/os.img

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/boot.bin: $(BOOT_DIR)/boot.asm | $(BUILD_DIR)
	nasm -f bin $< -o $@

$(BUILD_DIR)/kernel_entry.o: $(BOOT_DIR)/kernel_entry.asm | $(BUILD_DIR)
	nasm -f elf32 $< -o $@

$(BUILD_DIR)/E820_Memory_map.o: $(BOOT_DIR)/E820_Memory_map.asm | $(BUILD_DIR)
	nasm -f elf32 $< -o $@

$(BUILD_DIR)/printUint16.asm.o: $(BOOT_DIR)/printUint16.asm.asm | $(BUILD_DIR)
	nasm -f elf32 $< -o $@

$(BUILD_DIR)/idt_load.o: kernel/cpu/idt_load.asm | $(BUILD_DIR)
	nasm -f elf32 $< -o $@

$(BUILD_DIR)/isr.o: kernel/cpu/isr.asm | $(BUILD_DIR)
	nasm -f elf32 $< -o $@

$(BUILD_DIR)/kernel/%.o: kernel/%.c
	mkdir -p $(dir $@)
	i686-linux-gnu-gcc -ffreestanding \
		-fno-pie -fno-pic \
		-fno-stack-protector \
		-fno-builtin \
		-Ikernel/libc/include \
		-Ikernel/cpu/include \
		-Ikernel/memory/include \
		-c $< -o $@

$(BUILD_DIR)/kernel.elf: $(BUILD_DIR)/kernel_entry.o $(C_OBJECTS) $(BUILD_DIR)/idt_load.o $(BUILD_DIR)/isr.o linker.ld
	i686-linux-gnu-ld -T linker.ld \
		-o $@ \
		$(BUILD_DIR)/kernel_entry.o \
		$(C_OBJECTS) \
		$(BUILD_DIR)/idt_load.o	\
		$(BUILD_DIR)/isr.o	

$(BUILD_DIR)/kernel.bin: $(BUILD_DIR)/kernel.elf
	i686-linux-gnu-objcopy -O binary $< $@
	test $$(stat -c%s $@) -le 16384

$(BUILD_DIR)/os.img: $(BUILD_DIR)/boot.bin $(BUILD_DIR)/kernel.bin
	dd if=/dev/zero of=$@ bs=512 count=2880
	dd if=$(BUILD_DIR)/boot.bin of=$@ conv=notrunc
	dd if=$(BUILD_DIR)/kernel.bin of=$@ bs=512 seek=1 conv=notrunc

run: $(BUILD_DIR)/os.img
	qemu-system-i386 -drive format=raw,file=$(BUILD_DIR)/os.img,if=ide -m 32M

run_with_copy: $(BUILD_DIR)/os.img
	qemu-system-i386 -drive format=raw,file=$(BUILD_DIR)/os.img,if=ide -m 32M -display curses

objdump: $(BUILD_DIR)/kernel.elf
	i686-linux-gnu-objdump -d build/kernel.elf | code -r -

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean run