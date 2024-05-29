#ifndef ARMV8_10_CHECK_H
#define ARMV8_10_CHECK_H

#include "../arrays.h"
#include "../board.h"

bool isInCheck(piece_t *board, const int *currentPlayer, int prev);
bool hasLegalMoves(piece_t *board, int *currentPlayer, int prev);
bool checkForCheckmate(GameState *state);

#endif //ARMV8_10_CHECK_H
