#ifndef ARMV8_10_QUEEN_MOVES_H
#define ARMV8_10_QUEEN_MOVES_H

#include "../arrays.h"
#include "../board.h"
#include "move_validation.h"
#include "rook_moves.h"
#include "bishop_moves.h"

FixedArray qMoves(const piece_t *board, int pos);
FixedArraySmall qEndpoints(const piece_t *board, int pos);

#endif //ARMV8_10_QUEEN_MOVES_H
