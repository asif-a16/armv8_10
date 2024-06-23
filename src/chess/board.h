/*
Notes:
x represents an empty square
Capital letters are used for white pieces
N is used for knights and K for kings (just like in normal chess notation)
*/

#ifndef BOARD_H
#define BOARD_H

#include <stdio.h>
#include "piece_t.h"
#include "interface.h"
#include "moveLogic/get_moves.h"
#include "arrays.h"

/*#define newBoard {          \
     3, 2, 4, 1, 5, 4, 2, 3,\
     0, 0, 0, 0, 0, 0, 0, 0,\
    16,16,16,16,16,16,16,16,\
    16,16,16,16,16,16,16,16,\
    16,16,16,16,16,16,16,16,\
    16,16,16,16,16,16,16,16,\
     8, 8, 8, 8, 8, 8, 8, 8,\
    11,10,12, 9,13,12,10,11 \
}*/

void print_piece_chosen_BoardL(piece_t *board, FixedArray possible_moves);
void printBoard(piece_t *board);
void printBoardL(piece_t *board);
void print_piece_chosen_Board(piece_t *board, FixedArray possible_moves);
piece_t *initializeBoard();
piece_t *init_castling_into_check_board();
piece_t *init_pinned_Board();
piece_t *init_pinned_Board_black();
piece_t *init_whiteCanCheckmateH5xF7_Board();
piece_t *about_to_be_mated_board();
void printGameState(GameState *state);

#endif