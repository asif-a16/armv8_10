CC      ?= gcc
CFLAGS  ?= -std=c17 -g\
	-D_POSIX_SOURCE -D_DEFAULT_SOURCE\
	-Wall -Werror -Iinclude -I. -Ichess

.SUFFIXES: .c .o

.PHONY: all clean

all: assemble emulate chess

assemble: assemble.o
emulate: include/utils.o include/branch.o include/branch.o include/imm_arithmetic.o include/reg_arithmetic.o include/sdt.o include/execute.o emulate.o 
chess: chess/board.o

clean:
	$(RM) *.o assemble emulate include/*.o chess/*.o
