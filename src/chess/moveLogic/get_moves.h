#ifndef ARMV8_10_GET_MOVES_H
#define ARMV8_10_GET_MOVES_H

#include "piece_t.h"
#include <stdbool.h>

typedef struct {
    piece_t *board;
    int currentPlayer;
    int previousMove;
    bool wKingHasMoved, bKingHasMoved, wHRookHasMoved, wARookHasMoved, bHRookHasMoved, bARookHasMoved;
} GameState;

typedef struct {
    int strtPos;
    int endPos;
    piece_t pieceToMove;
    char startFile, endFile;
    int startRank, endRank;
} Move;

#include "../arrays.h"
#include "../board.h"

FixedArray getMoves(GameState state, Move move);
FixedArrayLarge allPossibleMoves(GameState state, Move move);
Move getValidMove(GameState *state);

#endif //ARMV8_10_GET_MOVES_H
