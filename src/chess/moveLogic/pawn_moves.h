#ifndef ARMV8_10_PAWN_MOVES_H
#define ARMV8_10_PAWN_MOVES_H

#include "../board.h"
#include "../arrays.h"

FixedArray allPossiblePawnMoves(const piece_t *board, int pos, int prev);
void addPossibleEnPassant(int pos, int prev, FixedArray *possibleMoves, piece_t piece);

#endif //ARMV8_10_PAWN_MOVES_H
