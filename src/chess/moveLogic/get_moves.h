#ifndef ARMV8_10_GET_MOVES_H
#define ARMV8_10_GET_MOVES_H

#include <stdbool.h>
#include "../piece_t.h"

typedef struct {
    int knights;
    int bishops;
    int total;
} PieceCounts;

typedef enum {
    None,
    Stalemate,
    Checkmate,
    InsufficientMaterial,
    FiftyMoveRule,
    ThreeFoldRepetition,
    Draw,
    Resignation,
} GameEnd;

typedef struct {
    piece_t *board;
    int currentPlayer;
    int previousMove;
    bool wKingHasMoved, bKingHasMoved, wHRookHasMoved, wARookHasMoved, bHRookHasMoved, bARookHasMoved;
    bool wWBishopCaptured, wBBishopCaptured, bWBishopCaptured, bBBishopCaptured;
    PieceCounts pieces;
    int counter;
    bool wCanEnPassant, bCanEnPassant;
    int whiteEnPassantPos, blackEnPassantPos;
    GameEnd endReason;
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
#include "move_execution.h"
#include "check.h"

FixedArray getPossibleMoves(piece_t *board, piece_t piece, int pos, int prevMove, GameState *state);
FixedArrayMassive allPossibleMoves(piece_t *board, int currentPlayer, int prev, GameState *state);
// FixedArrayMassive allMovesMassive(piece_t *board, int *currentPlayer, int prev);
Move getValidMove(GameState *state);
void copyBoard(piece_t dest[64], const piece_t src[64]);

 int calculatePos(int rank, char file);
#endif //ARMV8_10_GET_MOVES_H
