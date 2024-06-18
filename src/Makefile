CC      ?= gcc
CFLAGS  ?= -std=c17 -g \
	-D_POSIX_SOURCE -D_DEFAULT_SOURCE \
	-Wall -Iemulator -I. -Ichess -Ichess/moveLogic -Iassembler

chessExe = chessExe
chess_test = chess_test

.SUFFIXES: .c .o

.PHONY: all clean

all: assemble emulate #chess chess_tests

CHESS_OBJS = chess/arrays.o chess/board.o chess/piece_t.o chess/game_end.o \
	chess/moveLogic/get_moves.o chess/moveLogic/move_validation.o chess/moveLogic/check.o \
	chess/moveLogic/bishop_moves.o chess/moveLogic/pawn_moves.o chess/moveLogic/rook_moves.o \
	chess/moveLogic/queen_moves.o chess/moveLogic/knight_moves.o chess/moveLogic/king_moves.o \
	chess/moveLogic/move_execution.o chess/moveLogic/execute_pawn_move.o chess/checkIfThreeFoldRepetition.o

assemble: assembler/tokenizer.o assembler/symbol_table.o assembler/parser.o assembler/assembler.o assemble.o
emulate: emulator/utils.o emulator/branch.o emulator/imm_arithmetic.o emulator/reg_arithmetic.o emulator/sdt.o emulator/execute.o emulate.o
chess: $(CHESS_OBJS) chess/interface.o
	$(CC) $^ $(LDFLAGS) -o $(chessExe)

chess_tests: chess/tests/test.o chess/tests/test_utils.o $(CHESS_OBJS)
	$(CC) $^ $(LDFLAGS) -o $(chess_test)

chess/tests/test.o: chess/tests/test.c
	$(CC) $(CFLAGS) -c $< -o $@

chess/tests/test_utils.o: chess/tests/test_utils.c chess/tests/test_utils.h
	$(CC) $(CFLAGS) -c $< -o $@

chess/interface.o: chess/interface.c chess/board.h chess/moveLogic/get_moves.h
	$(CC) $(CFLAGS) -c $< -o $@

chess/arrays.o: chess/arrays.c
	$(CC) $(CFLAGS) -c $< -o $@

chess/board.o: chess/board.c chess/piece_t.h chess/arrays.h
	$(CC) $(CFLAGS) -c $< -o $@

chess/piece_t.o: chess/piece_t.c chess/arrays.h
	$(CC) $(CFLAGS) -c $< -o $@

chess/game_end.o: chess/game_end.c chess/moveLogic/move_execution.h
	$(CC) $(CFLAGS) -c $< -o $@

chess/moveLogic/move_validation.o: chess/moveLogic/move_validation.c chess/arrays.h chess/board.h
	$(CC) $(CFLAGS) -c $< -o $@

chess/moveLogic/get_moves.o: chess/moveLogic/get_moves.c chess/arrays.h chess/board.h chess/moveLogic/bishop_moves.h chess/moveLogic/pawn_moves.h chess/moveLogic/rook_moves.h chess/moveLogic/queen_moves.h chess/moveLogic/knight_moves.h chess/moveLogic/king_moves.h
	$(CC) $(CFLAGS) -c $< -o $@

chess/moveLogic/move_execution.o: chess/moveLogic/move_execution.c chess/moveLogic/get_moves.h
	$(CC) $(CFLAGS) -c $< -o $@

chess/moveLogic/execute_pawn_move.o: chess/moveLogic/execute_pawn_move.c chess/moveLogic/move_execution.h chess/moveLogic/pawn_moves.h
	$(CC) $(CFLAGS) -c $< -o $@

chess/moveLogic/bishop_moves.o: chess/moveLogic/bishop_moves.c chess/arrays.h chess/board.h
	$(CC) $(CFLAGS) -c $< -o $@

chess/moveLogic/pawn_moves.o: chess/moveLogic/pawn_moves.c chess/arrays.h chess/board.h
	$(CC) $(CFLAGS) -c $< -o $@

chess/moveLogic/rook_moves.o: chess/moveLogic/rook_moves.c chess/arrays.h chess/board.h
	$(CC) $(CFLAGS) -c $< -o $@

chess/moveLogic/queen_moves.o: chess/moveLogic/queen_moves.c chess/arrays.h chess/board.h
	$(CC) $(CFLAGS) -c $< -o $@

chess/moveLogic/knight_moves.o: chess/moveLogic/knight_moves.c chess/arrays.h chess/board.h
	$(CC) $(CFLAGS) -c $< -o $@

chess/moveLogic/king_moves.o: chess/moveLogic/king_moves.c chess/arrays.h chess/board.h
	$(CC) $(CFLAGS) -c $< -o $@

chess/moveLogic/check.o: chess/moveLogic/check.c chess/arrays.h chess/board.h chess/moveLogic/get_moves.h
	$(CC) $(CFLAGS) -c $< -o $@

chess/checkIfThreeFoldRepetition.o: chess/checkIfThreeFoldRepetition.c chess/arrays.h chess/board.h chess/moveLogic/get_moves.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) *.o assemble emulate emulator/*.o chess/*.o chess/moveLogic/*.o assembler/*.o
