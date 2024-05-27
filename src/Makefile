CC      ?= gcc
CFLAGS  ?= -std=c17 -g\
	-D_POSIX_SOURCE -D_DEFAULT_SOURCE\
	-Wall -Werror -Iemulator -I. -Ichess -Iassembler

.SUFFIXES: .c .o

.PHONY: all clean

all: assemble emulate chess

assemble: assembler/tokenizer.o assembler/symbol_table.o assembler/parser.o assembler/assembler.o assemble.o
emulate: emulator/utils.o emulator/branch.o emulator/branch.o emulator/imm_arithmetic.o emulator/reg_arithmetic.o emulator/sdt.o emulator/execute.o emulate.o 
chess: chess/board.o

clean:
	$(RM) *.o assemble emulate emulator/*.o chess/*.o assembler/*.o
