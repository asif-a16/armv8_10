#ifndef ARMV8_10_KNIGHT_MOVES_H
#define ARMV8_10_KNIGHT_MOVES_H

#include "../arrays.h"
#include "../piece_t.h"

void nMoves(FixedArray *validMoves, piece_t *board, int pos);
void nEndpoints(FixedArraySmall *endpoints, piece_t *board, int pos);

#endif //ARMV8_10_KNIGHT_MOVES_H
