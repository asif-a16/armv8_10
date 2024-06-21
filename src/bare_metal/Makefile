CROSS_COMPILE = aarch64-none-elf-
CC = $(CROSS_COMPILE)gcc
OBJCOPY = $(CROSS_COMPILE)objcopy

CFLAGS = -Wall -O2 -g -nostartfiles -nostdlib -ffreestanding -mcpu=cortex-a53 -fpic
IGNORE_WARNINGS = -fcompare-debug-second -Wno-array-bounds -Wno-aggressive-loop-optimizations
LDFLAGS = -T linker.ld -Wl,--no-warn-rwx-segment

MAIN_SRC = $(wildcard src/*.c)
MAIN_OBJ = $(MAIN_SRC:.c=.o)
CHESS_SRC = $(wildcard src/chess_library/utils/moveLogic/*.c) $(wildcard src/chess_library/utils/*.c) $(wildcard src/chess_library/*.c)
CHESS_OBJ = $(CHESS_SRC:.c=.o)
OBJ = src/start.o $(CHESS_OBJ) $(MAIN_OBJ) libc.a

all: clean kernel8.img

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
