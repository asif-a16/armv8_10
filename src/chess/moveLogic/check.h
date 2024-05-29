#ifndef ARMV8_10_CHECK_H
#define ARMV8_10_CHECK_H

#include "../arrays.h"
#include "../board.h"

bool isInCheck(GameState state, Move move);
bool hasLegalMoves(GameState state, Move move);
bool checkForCheckmate(GameState *state);

#endif //ARMV8_10_CHECK_H
