#ifndef ARMV8_10_PAWN_MOVES_H
#define ARMV8_10_PAWN_MOVES_H

#include "../board.h"
#include "../arrays.h"

FixedArray allPossibleWhitePawnMoves(const piece_t *board, int pos, int prev, GameState *state);
FixedArray allPossibleBlackPawnMoves(const piece_t *board, int pos, int prev, GameState *state);
void addPossibleWhiteEnPassantToArray(int pos, int prev, FixedArray *arrayToAddTo, GameState *state);
void addPossibleBlackEnPassantToArray(int pos, int prev, FixedArray *arrayToAddTo, GameState *state);
bool whitePawnIsOnOriginalRank(int pos);
bool blackPawnIsOnOriginalRank(int pos);
bool pawnIsOnFinalRank(int pos);

#endif //ARMV8_10_PAWN_MOVES_H
