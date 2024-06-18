#ifndef ARMV8_10_CHECK_H
#define ARMV8_10_CHECK_H

#include "../arrays.h"
#include "get_moves.h"
#include "../../chess_lib.h"

bool isInCheck(GameState *state);
bool hasLegalMoves(GameState state);
void checkIfCheckmatedOrStalemateAndUpdateState(GameState *state);
bool simulateAndValidateMove(GameState *state, int startPos, FixedArray *possibleMoves);

#endif //ARMV8_10_CHECK_H
