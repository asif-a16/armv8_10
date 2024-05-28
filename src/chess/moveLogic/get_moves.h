#ifndef ARMV8_10_GET_MOVES_H
#define ARMV8_10_GET_MOVES_H

#include "../arrays.h"
#include "../board.h"

FixedArray getMoves(piece_t *board, piece_t piece, int pos, int prevMove);
FixedArrayLarge allPossibleMoves(piece_t *board, int *currentPlayer, int prev);
FixedArrayLarge allMoves(piece_t *board, int *currentPlayer, int prev);
FixedArrayMassive allMovesMassive(piece_t *board, int *currentPlayer, int prev);

#endif //ARMV8_10_GET_MOVES_H
