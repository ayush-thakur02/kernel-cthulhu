CC ?= gcc
CFLAGS ?= -std=c11 -O2 -ffreestanding -fno-stack-protector -fno-pic -fno-pie \
	-mno-red-zone -mno-sse -mno-mmx -mno-80387 -mcmodel=small \
	-Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -Iinclude -Ikernel
ASFLAGS ?= -ffreestanding -fno-pic -mno-red-zone
LDFLAGS ?= -T linker.ld -nostdlib
LDLIBS ?= -lgcc
HOST_CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror -DHOST_TEST \
	-Iinclude -Ikernel -Itests

BUILD_DIR := build
BIN_DIR := bin
KERNEL_C := $(wildcard kernel/*.c)
KERNEL_S := $(wildcard kernel/*.S)
KERNEL_OBJ := $(patsubst kernel/%.c,$(BUILD_DIR)/kernel/%.o,$(KERNEL_C)) \
	$(patsubst kernel/%.S,$(BUILD_DIR)/kernel/%.asm.o,$(KERNEL_S))
HOST_SRC := kernel/lib.c kernel/pmm.c tests/run_tests.c tests/test_pmm.c \
	tests/test_lib.c tests/test_ring.c
HOST_OBJ := $(patsubst %.c,$(BUILD_DIR)/host/%.o,$(HOST_SRC))
KERNEL := $(BIN_DIR)/kernel-cthulhu.elf
HOST_TEST := $(BIN_DIR)/test_kernel-cthulhu

.PHONY: all test-host run smoke check-multiboot docker clean

all: $(KERNEL)

$(BUILD_DIR) $(BIN_DIR) $(BUILD_DIR)/kernel $(BUILD_DIR)/host \
	$(BUILD_DIR)/host/kernel $(BUILD_DIR)/host/tests:
	mkdir -p $@

$(BUILD_DIR)/kernel/%.o: kernel/%.c | $(BUILD_DIR)/kernel
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/kernel/%.asm.o: kernel/%.S | $(BUILD_DIR)/kernel
	$(CC) $(ASFLAGS) -c $< -o $@

$(KERNEL): $(KERNEL_OBJ) | $(BIN_DIR)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(BUILD_DIR)/host/%.o: %.c | $(BUILD_DIR)/host/kernel $(BUILD_DIR)/host/tests
	$(CC) $(HOST_CFLAGS) -c $< -o $@

$(HOST_TEST): $(HOST_OBJ) | $(BIN_DIR)
	$(CC) -o $@ $^

test-host: $(HOST_TEST)
	./$(HOST_TEST)

check-multiboot: $(KERNEL)
	sh scripts/check_multiboot.sh $(KERNEL)

run: $(KERNEL)
	qemu-system-x86_64 -kernel $(KERNEL) -serial stdio -display none -no-reboot

smoke: $(KERNEL)
	sh scripts/qemu_smoke.sh $(KERNEL)

docker:
	docker build -t kernel-cthulhu .

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)
