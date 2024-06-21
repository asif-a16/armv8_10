#ifndef ARMV8_10_ROOK_MOVES_H
#define ARMV8_10_ROOK_MOVES_H
#include "../arrays.h"
#include "move_validation.h"

void rMoves(FixedArray *validMoves, piece_t *board, int pos);
void rEndpoints(FixedArraySmall *endpoints, piece_t *board, int pos);

#endif //ARMV8_10_ROOK_MOVES_H
