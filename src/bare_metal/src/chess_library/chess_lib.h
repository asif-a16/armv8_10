#ifndef ARMV8_10_CHESS_LIB_H
#define ARMV8_10_CHESS_LIB_H

#include <stdbool.h>
#include <stdint.h>

#include "utils/piece_t.h"

#define MAX_HISTORY 100
#define MAX_FEN_SIZE 96
#define WHITE_PLAYER 0
#define BLACK_PLAYER 1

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
  char fen[MAX_FEN_SIZE];
} Fen;

typedef struct {
  int strtPos;
  int endPos;
  piece_t pieceToMove;
} Move;



typedef struct {
  piece_t board[64];
  int currentPlayer;
  int previousMove;
  bool wKingHasMoved, bKingHasMoved, wHRookHasMoved, wARookHasMoved, bHRookHasMoved, bARookHasMoved;
  bool wWBishopCaptured, wBBishopCaptured, bWBishopCaptured, bBBishopCaptured;
  int pc_knights;
  int pc_bishops;
  int pc_total;
  int counter;
  bool isVirtual;
  Fen history[MAX_FEN_SIZE];
  int history_size;
  GameEnd endReason;
  bool pieceIsSelected;
  bool promotePawn;
  int pieceSelectedPos;
  Move prevPawnMove;
  uint8_t extra_update[2];
} GameState;

#include "utils/arrays.h"
#include "utils/checkIfThreeFoldRepetition.h"
#include "utils/moveLogic/move_validation.h"

void initializeGameState(GameState *state);
void get_moves(FixedArray *validmoves, int pos, GameState *state);
void executeMove(int endPos, GameState *state);
void updatePostMove(GameState *state);
void promotePawn(GameState *state, int chosenPiece);
void resetBoardState(GameState *state);
void reset_special_update_squares(GameState *state);

// Helpers
void switchPlayer(int *currentPlayer);
void copyGameState(GameState *to, GameState *from);

#endif  // ARMV8_10_CHESS_LIB_H
