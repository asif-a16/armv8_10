#ifndef ARMV8_10_KING_MOVES_H
#define ARMV8_10_KING_MOVES_H

#include "../arrays.h"
#include "../board.h"
#include "../../chess_lib.h"

FixedArray kMoves(piece_t *board, int pos);
FixedArraySmall kEndpoints(piece_t *board, int pos);
bool whiteCanCastleShort(GameState *state);
bool whiteCanCastleLong(GameState *state);
bool blackCanCastleShort(GameState *state);
bool blackCanCastleLong(GameState *state);

#endif //ARMV8_10_KING_MOVES_H
