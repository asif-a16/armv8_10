#ifndef ARMV8_10_PAWN_MOVES_H
#define ARMV8_10_PAWN_MOVES_H

#include "../board.h"
#include "../arrays.h"

FixedArray pmove(piece_t *board, piece_t pawn, int pos, int prev, int white);
// FixedArray bpmove(piece_t *board, piece_t pawn, int pos, int prev);

#endif //ARMV8_10_PAWN_MOVES_H
