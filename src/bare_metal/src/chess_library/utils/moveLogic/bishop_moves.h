#ifndef ARMV8_10_BISHOP_MOVES_H
#define ARMV8_10_BISHOP_MOVES_H
#include "../arrays.h"
#include "move_validation.h"

void bMoves(FixedArray *validMoves, piece_t *board, int pos);
void bEndpoints(FixedArraySmall *endpoints, piece_t *board, int pos);

#endif  // ARMV8_10_BISHOP_MOVES_H
