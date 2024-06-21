#ifndef ARMV8_10_QUEEN_MOVES_H
#define ARMV8_10_QUEEN_MOVES_H

#include "../arrays.h"
#include "move_validation.h"
#include "rook_moves.h"
#include "bishop_moves.h"

void qMoves(FixedArray *validMoves, piece_t *board, int pos);
void qEndpoints(FixedArraySmall *endpoints, piece_t *board, int pos);

#endif //ARMV8_10_QUEEN_MOVES_H
