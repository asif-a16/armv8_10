#ifndef ARMV8_10_CHECKIFTHREEFOLDREPETITION_H
#define ARMV8_10_CHECKIFTHREEFOLDREPETITION_H

#include "moveLogic/check.h"
#include "moveLogic/get_moves.h"
#include <stdbool.h>
#include "interface.h"

bool checkIfThreeFoldRepetition(GameState *state);
char* stateStr(GameState *state, char *stateString);
int countFenOccurrences(const FenHistory *history, const char *fen);
FenHistory initializeFenHistory();
void resetFenHistory(FenHistory *history);

#endif //ARMV8_10_CHECKIFTHREEFOLDREPETITION_H
