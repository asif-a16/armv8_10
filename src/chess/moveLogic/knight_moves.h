#ifndef ARMV8_10_KNIGHT_MOVES_H
#define ARMV8_10_KNIGHT_MOVES_H

#include "../arrays.h"
#include "../board.h"

FixedArray allPossibleKnightMoves(const piece_t *board, piece_t knight, int pos);

#endif //ARMV8_10_KNIGHT_MOVES_H
