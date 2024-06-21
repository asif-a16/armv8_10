#ifndef ARMV8_10_CHECK_H
#define ARMV8_10_CHECK_H

#include "../arrays.h"
#include "../board.h"
#include "get_moves.h"

bool isInCheck(GameState *state);
bool hasLegalMoves(GameState state);
void checkIfCheckmatedOrStalemateAndUpdateState(GameState *state);
bool simulateAndValidateMove(GameState *state, int startPos, FixedArray possibleMoves);
bool simulateAndValidateMoveSingle(GameState *state, int startPos, int endpos);

#endif //ARMV8_10_CHECK_H
