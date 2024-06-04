#ifndef ARMV8_10_BISHOP_MOVES_H
#define ARMV8_10_BISHOP_MOVES_H
#include "move_validation.h"
#include "../board.h"
#include "../arrays.h"

FixedArray bMoves(const piece_t *board, int pos);
FixedArraySmall bEndpoints(const piece_t *board, int pos);

#endif //ARMV8_10_BISHOP_MOVES_H
