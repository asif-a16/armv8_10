#ifndef ARMV8_10_KING_MOVES_H
#define ARMV8_10_KING_MOVES_H

#include "../../chess_lib.h"
#include "../arrays.h"
#include "queen_moves.h"

void kMoves(FixedArray *validMoves, piece_t *board, int pos);
void kEndpoints(FixedArraySmall *endpoints, piece_t *board, int pos);
bool whiteCanCastleShort(GameState *state);
bool whiteCanCastleLong(GameState *state);
bool blackCanCastleShort(GameState *state);
bool blackCanCastleLong(GameState *state);

#endif  // ARMV8_10_KING_MOVES_H
