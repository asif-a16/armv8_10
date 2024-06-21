#ifndef ARMV8_10_GAME_END_H
#define ARMV8_10_GAME_END_H

#include "moveLogic/move_execution.h"
#include <stdbool.h>

bool hasGameEnded(GameState *state);
void evaluateGameTermination(GameState *state);

#endif //ARMV8_10_GAME_END_H
