#ifndef ARMV8_10_PAWN_MOVES_H
#define ARMV8_10_PAWN_MOVES_H

#include "../board.h"
#include "../arrays.h"

FixedArray allPossibleWhitePawnMoves(piece_t *board, int pos, int prev);
FixedArray allPossibleBlackPawnMoves(piece_t *board, int pos, int prev);
bool whitePawnIsOnOriginalRank(int pos);
bool blackPawnIsOnOriginalRank(int pos);

#endif //ARMV8_10_PAWN_MOVES_H
