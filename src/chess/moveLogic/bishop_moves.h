#ifndef ARMV8_10_BISHOP_MOVES_H
#define ARMV8_10_BISHOP_MOVES_H
#include "move_validation.h"
#include "../board.h"
#include "../arrays.h"

FixedArray allPossibleBishopMoves(const piece_t *board, int startpos, int turn);

#endif //ARMV8_10_BISHOP_MOVES_H
