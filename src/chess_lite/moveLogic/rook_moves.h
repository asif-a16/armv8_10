#ifndef ARMV8_10_ROOK_MOVES_H
#define ARMV8_10_ROOK_MOVES_H
#include "../arrays.h"
#include "../board.h"
#include "move_validation.h"

FixedArray rMoves(const piece_t *board, int pos);
FixedArraySmall rEndpoints(const piece_t *board, int pos);

#endif //ARMV8_10_ROOK_MOVES_H
