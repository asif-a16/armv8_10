CROSS_COMPILE = aarch64-none-elf-
CC = $(CROSS_COMPILE)gcc
OBJCOPY = $(CROSS_COMPILE)objcopy

CFLAGS = -Wall -O2 -g -nostartfiles -nostdlib -ffreestanding -mcpu=cortex-a53 -fpic
IGNORE_WARNINGS = -fcompare-debug-second -Wno-array-bounds
LDFLAGS = -T linker.ld -Wl,--no-warn-rwx-segment

MAIN_OBJ = src/start.o src/gpio.o src/uart.o src/mbox.o src/lfb.o src/delays.o src/spi.o src/graphics.o src/display.o src/led.o src/main.o libc.a
CHESS_SRC = $(wildcard src/chess_library/utils/moveLogic/*.c) $(wildcard src/chess_library/utils/*.c) $(wildcard src/chess_library/*.c)
CHESS_OBJ = $(CHESS_SRC:.c=.o)
OBJ = $(CHESS_OBJ) $(MAIN_OBJ) 

all: clean print_all_objs kernel8.img

print_all_objs:
	@echo $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) $(IGNORE_WARNINGS) -c $< -o $@

%.o: %.s
	$(CC) $(CFLAGS) -c $< -o $@

src/font_sfn.o: src/font.sfn
	$(CROSS_COMPILE)ld -r -b binary -o src/font_sfn.o src/font.sfn

kernel8.img: $(OBJ) src/font_sfn.o
	$(CC) $(CFLAGS) $(LDFLAGS) -o kernel8.elf src/font_sfn.o $(OBJ)  
	$(OBJCOPY) kernel8.elf -O binary kernel8.img

clean:
	rm -f src/*.o src/chess_library/*.o src/chess_library/utils/*.o src/chess_library/utils/moveLogic/*.o kernel8.elf kernel8.img

.PHONY: all clean
