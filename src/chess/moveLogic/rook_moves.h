#ifndef ARMV8_10_ROOK_MOVES_H
#define ARMV8_10_ROOK_MOVES_H
#include "../arrays.h"
#include "../board.h"
#include "move_validation.h"

FixedArray allPossibleRookMoves(const piece_t *board, int startPosition, int turn);

#endif //ARMV8_10_ROOK_MOVES_H
