#ifndef ARMV8_10_PAWN_MOVES_H
#define ARMV8_10_PAWN_MOVES_H

#include "../board.h"
#include "../arrays.h"

// FixedArray wpmove(piece_t *board, piece_t pawn, int pos, int prev);
// FixedArray bpmove(piece_t *board, piece_t pawn, int pos, int prev);

FixedArray pmove(piece_t *board, piece_t pawn, int pos, int prev, int white);

#endif //ARMV8_10_PAWN_MOVES_H
