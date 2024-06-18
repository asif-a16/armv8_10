#ifndef ARMV8_10_CHECKIFTHREEFOLDREPETITION_H
#define ARMV8_10_CHECKIFTHREEFOLDREPETITION_H

#include "moveLogic/check.h"
#include "moveLogic/get_moves.h"
#include <stdbool.h>

bool checkIfThreeFoldRepetition(GameState *state);
char* stateStr(GameState *state, char *stateString);
int countFenOccurrences(GameState *state, const char *fen);
void resetFenHistory(GameState *state);

#endif //ARMV8_10_CHECKIFTHREEFOLDREPETITION_H
