#ifndef ARMV8_10_PAWN_MOVES_H
#define ARMV8_10_PAWN_MOVES_H

#include "../arrays.h"
#include "../piece_t.h"

void pEndpoints(FixedArraySmall *endpoints, const piece_t *board, int pos, int prev);
void addEnPassant(int pos, int prev, FixedArraySmall *possibleMoves, piece_t piece);
void pMoves(FixedArray *validMoves, const piece_t *board, int pos, int prev);

#endif  // ARMV8_10_PAWN_MOVES_H
