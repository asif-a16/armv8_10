#ifndef ARMV8_10_PAWN_MOVES_H
#define ARMV8_10_PAWN_MOVES_H

#include "../board.h"
#include "../arrays.h"

FixedArray allPossibleWhitePawnMoves(const piece_t *board, int pos, int prev);
FixedArray allPossibleBlackPawnMoves(const piece_t *board, int pos, int prev);
FixedArray allPossiblePawnMoves(const piece_t *board, int pos, int prev);
void addPossibleWhiteEnPassantToArray(int pos, int prev, FixedArray *arrayToAddTo);
void addPossibleBlackEnPassantToArray(int pos, int prev, FixedArray *arrayToAddTo);
void addPossibleEnPassant(int pos, int prev, FixedArray *possibleMoves, piece_t piece);
bool whitePawnIsOnOriginalRank(int pos);
bool blackPawnIsOnOriginalRank(int pos);
bool pawnIsOnFinalRank(int pos);

#endif //ARMV8_10_PAWN_MOVES_H
