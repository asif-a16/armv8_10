#ifndef ARMV8_10_KING_MOVES_H
#define ARMV8_10_KING_MOVES_H

#include "../arrays.h"
#include "../board.h"
#include "get_moves.h"

FixedArray allPossibleKingMoves(piece_t *board, piece_t king, int pos);
bool whiteCanCastleShort(GameState state);
bool whiteCanCastleLong(GameState state);
bool blackCanCastleShort(GameState state);
bool blackCanCastleLong(GameState state);

#endif //ARMV8_10_KING_MOVES_H
