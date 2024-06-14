CROSS_COMPILE = aarch64-none-elf-
CC = $(CROSS_COMPILE)gcc
OBJCOPY = $(CROSS_COMPILE)objcopy

CFLAGS = -Wall -O2 -g -nostartfiles -nostdlib -ffreestanding -mcpu=cortex-a53 -fpic
IGNORE_WARNINGS = -fcompare-debug-second -Wno-array-bounds
LDFLAGS = -T linker.ld -Wl,--no-warn-rwx-segment

OBJ = src/start.o src/gpio.o src/uart.o src/mbox.o src/lfb.o src/delays.o src/spi.o src/graphics.o src/display.o src/led.o src/main.o src/syscalls.o libc.a

all: clean kernel8.img

%.o: %.c
	$(CC) $(CFLAGS) $(IGNORE_WARNINGS) -c $< -o $@

%.o: %.s
	$(CC) $(CFLAGS) -c $< -o $@

src/font_sfn.o: src/font.sfn
	$(CROSS_COMPILE)ld -r -b binary -o src/font_sfn.o src/font.sfn

src/spacing_sfn.o: src/spacing.sfn
	$(CROSS_COMPILE)ld -r -b binary -o src/spacing_sfn.o src/spacing.sfn

src/chess_sfn.o: src/chess.sfn
	$(CROSS_COMPILE)ld -r -b binary -o src/chess_sfn.o src/chess.sfn

kernel8.img: $(OBJ) src/font_sfn.o src/spacing_sfn.o src/chess_sfn.o
	$(CC) $(CFLAGS) $(LDFLAGS) -o kernel8.elf src/font_sfn.o src/spacing_sfn.o src/chess_sfn.o $(OBJ) 
	$(OBJCOPY) kernel8.elf -O binary kernel8.img

clean:
	rm -f src/*.o kernel8.elf kernel8.img

.PHONY: all clean
