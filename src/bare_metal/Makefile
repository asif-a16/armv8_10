CROSS_COMPILE = aarch64-none-elf-
CC = $(CROSS_COMPILE)gcc
OBJCOPY = $(CROSS_COMPILE)objcopy

# Include STD lib
CFLAGS = -Wall -O2 -g -nostartfiles -nostdlib -ffreestanding -mgeneral-regs-only -mcpu=cortex-a53
LDFLAGS = -T linker.ld

# Add syscalls.o to the list of object files
OBJ = src/start.o src/main.o

all: kernel8.img

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.s
	$(CC) $(CFLAGS) -c $< -o $@

kernel8.img: $(OBJ)
	$(CC) $(CFLAGS) $(LDFLAGS) -o kernel8.elf $(OBJ)
	$(OBJCOPY) kernel8.elf -O binary kernel8.img

clean:
	rm -f src/*.o syscalls.o kernel8.elf kernel8.img

.PHONY: all clean
