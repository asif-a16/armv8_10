#ifndef ARMV8_10_PAWN_MOVES_H
#define ARMV8_10_PAWN_MOVES_H

#include "../arrays.h"
#include "../piece_t.h"

FixedArraySmall pEndpoints(const piece_t *board, int pos, int prev);
void addEnPassant(int pos, int prev, FixedArraySmall *possibleMoves, piece_t piece);
FixedArray pMoves(const piece_t *board, int pos, int prev);

#endif //ARMV8_10_PAWN_MOVES_H
