CROSS_COMPILE = aarch64-none-elf-
CC = $(CROSS_COMPILE)gcc
AR = $(CROSS_COMPILE)ar

CFLAGS = -Wall -O2 -g -nostartfiles -nostdlib -ffreestanding -mcpu=cortex-a53 -fpic
IGNORE_WARNINGS = -fcompare-debug-second -Wno-array-bounds

# Everything in this directory with *.o, everything in utils/ with *.o, and everything in utils/moveLogic/ with *.o
SRC = $(wildcard utils/moveLogic/*.c) $(wildcard utils/*.c) $(wildcard *.c)
OBJ = $(SRC:.c=.o)

all: clean chess.a

%.o: %.c
	$(CC) $(CFLAGS) $(IGNORE_WARNINGS) -c $< -o $@

chess.a: $(OBJ)
	$(AR) rcs chess.a $(OBJ)

clean:
	rm -f *.o chess.a utils/*.o utils/moveLogic/*.o

.PHONY: all clean
