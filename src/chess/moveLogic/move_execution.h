#ifndef ARMV8_10_MOVE_EXECUTION_H
#define ARMV8_10_MOVE_EXECUTION_H

#include "get_moves.h"

void executeMove(GameState *state, Move move);
void switchPlayer(int *currentPlayer);

#endif //ARMV8_10_MOVE_EXECUTION_H
