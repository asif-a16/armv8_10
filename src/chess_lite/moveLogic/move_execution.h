#ifndef ARMV8_10_MOVE_EXECUTION_H
#define ARMV8_10_MOVE_EXECUTION_H

#include "get_moves.h"
#include "execute_pawn_move.h"
#include "king_moves.h" 
#include "get_moves.h"

void executeMove(GameState *state, Move move);
void switchPlayer(int *currentPlayer);

#endif //ARMV8_10_MOVE_EXECUTION_H
