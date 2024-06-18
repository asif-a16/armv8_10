#ifndef ARMV8_10_GET_MOVES_H
#define ARMV8_10_GET_MOVES_H

#include <stdbool.h>
#include "../piece_t.h"
#include "../arrays.h"

#define MAX_HISTORY 100
#define MAX_FEN_SIZE 96

/*typedef struct {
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
} GameState;

typedef struct {
    int strtPos;
    int endPos;
    piece_t pieceToMove;
} Move;*/

#include "get_moves.h"
#include "king_moves.h" 
#include "check.h"

void getPossibleMoves(FixedArray *possibleMoves, piece_t *board, int pos, int prevMove);
void getEndpoints(FixedArraySmall *endpoints, piece_t *board, int pos, int prevMove);
void allEndpoints(FixedArrayLarge *endpoints, piece_t *board, int currentPlayer, int prev);
// FixedArrayMassive allMovesMassive(piece_t *board, int *currentPlayer, int prev);
Move getValidMove(GameState *state);
void copyBoard(piece_t dest[64], const piece_t src[64]);
int calculatePos(int rank, char file);
Move getValidMoveForTest(GameState *state, const char *startSquare, const char *endSquare);

#endif //ARMV8_10_GET_MOVES_H
