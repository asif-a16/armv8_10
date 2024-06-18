#ifndef ARMV8_10_CHESS_LIB_H
#define ARMV8_10_CHESS_LIB_H

#include <stdbool.h>
#include "utils/piece_t.h"

#define MAX_HISTORY 100
#define MAX_FEN_SIZE 96
#define WHITE_PLAYER 0
#define BLACK_PLAYER 1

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
    char fenPositions[MAX_HISTORY][MAX_FEN_SIZE];
    int size;
} FenHistory;

typedef struct {
    int strtPos;
    int endPos;
    piece_t pieceToMove;
} Move;

typedef struct {
    piece_t *board;
    int currentPlayer;
    int previousMove;
    bool wKingHasMoved, bKingHasMoved, wHRookHasMoved, wARookHasMoved, bHRookHasMoved, bARookHasMoved;
    bool wWBishopCaptured, wBBishopCaptured, bWBishopCaptured, bBBishopCaptured;
    PieceCounts pieces;
    int counter;
    bool isVirtual;
    FenHistory history;
    GameEnd endReason;
    bool pieceIsSelected;
    bool promotePawn;
    int pieceSelectedPos;
    Move prevPawnMove;
} GameState;

#include "utils/checkIfThreeFoldRepetition.h"
#include "utils/arrays.h"
#include "utils/moveLogic/move_validation.h"

GameState initializeGameState(piece_t board_array[64]);
FixedArray get_moves(int pos, GameState *state);
void executeMove(int endPos, GameState *state);
void promotePawn(GameState *state, int chosenPiece);

// Helpers
void switchPlayer(int *currentPlayer);

#endif //ARMV8_10_CHESS_LIB_H
