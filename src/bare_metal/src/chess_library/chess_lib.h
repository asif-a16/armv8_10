#ifndef ARMV8_10_CHESS_LIB_H
#define ARMV8_10_CHESS_LIB_H

#include <stdbool.h>

#define MAX_HISTORY 100
#define MAX_FEN_SIZE 96
#define WHITE 0
#define BLACK 1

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

typedef enum {
    P = 0,
    Q = 1,
    N = 2,
    R = 3,
    B = 4,
    K = 5,
    p = 8,
    q,
    n,
    r,
    b,
    k,
    x = 16
} piece_t;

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

#include "/utils/checkIfThreeFoldRepetition.h"
#include "/utils/arrays.h"
#include "/utils/moveLogic/move_validation.h"

GameState initializeGameState(piece_t board_array[64]);
FixedArray get_moves(int pos, GameState *state);
void executeMove(int endPos, GameState *state, FixedArray *validmoves);
void promotePawn(GameState *state, int chosenPiece);

#endif //ARMV8_10_CHESS_LIB_H
