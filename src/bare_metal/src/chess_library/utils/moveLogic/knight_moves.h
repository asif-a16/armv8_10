#ifndef ARMV8_10_KNIGHT_MOVES_H
#define ARMV8_10_KNIGHT_MOVES_H

#include "../arrays.h"
#include "../piece_t.h"

FixedArray nMoves(const piece_t *board, int pos);
FixedArraySmall nEndpoints(const piece_t *board, int pos);

#endif //ARMV8_10_KNIGHT_MOVES_H
