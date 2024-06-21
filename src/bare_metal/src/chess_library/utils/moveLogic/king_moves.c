#include "king_moves.h"

#include <stdbool.h>

#include "move_validation.h"

bool whiteCanCastleShort(GameState *state) {
  piece_t *board = state->board;
  FixedArrayLarge enemyMoves;
  allEndpoints(&enemyMoves, board, BLACK_PLAYER, state->previousMove);
  if (!isInLargeArray(&enemyMoves, 4) && !isInLargeArray(&enemyMoves, 5) && !isInLargeArray(&enemyMoves, 6) && !state->wKingHasMoved && !state->wHRookHasMoved && board[7] == R) {
    return (board[5] == x && board[6] == x);
  } else
    return false;
}

bool whiteCanCastleLong(GameState *state) {
  piece_t *board = state->board;
  FixedArrayLarge enemyMoves;
  allEndpoints(&enemyMoves, board, BLACK_PLAYER, state->previousMove);
  if (!isInLargeArray(&enemyMoves, 2) && !isInLargeArray(&enemyMoves, 3) && !isInLargeArray(&enemyMoves, 4) && !state->wKingHasMoved && !state->wARookHasMoved && board[0] == R) {
    return (board[1] == x && board[2] == x && board[3] == x);
  } else
    return false;
}

bool blackCanCastleShort(GameState *state) {
  piece_t *board = state->board;
  FixedArrayLarge enemyMoves;
  allEndpoints(&enemyMoves, board, WHITE_PLAYER, state->previousMove);
  if (!isInLargeArray(&enemyMoves, 60) && !isInLargeArray(&enemyMoves, 61) && !isInLargeArray(&enemyMoves, 62) && !state->bKingHasMoved && !state->bHRookHasMoved && board[63] == r) {
    return (board[61] == x && board[62] == x);
  } else
    return false;
}

bool blackCanCastleLong(GameState *state) {
  piece_t *board = state->board;
  FixedArrayLarge enemyMoves;
  allEndpoints(&enemyMoves, board, WHITE_PLAYER, state->previousMove);
  if (!isInLargeArray(&enemyMoves, 58) && !isInLargeArray(&enemyMoves, 59) && !isInLargeArray(&enemyMoves, 60) && !state->bKingHasMoved && !state->bARookHasMoved && board[56] == r) {
    return (board[57] == x && board[58] == x && board[59] == x);
  } else
    return false;
}

void kEndpoints(FixedArraySmall *endpoints, piece_t *board, int pos) {
  initFixedArraySmall(endpoints);

  FixedArraySmall possibleMoves;
  initFixedArraySmall(&possibleMoves);
  if (pos >= 8) {
    addElementSmall(&possibleMoves, pos - 8);
    if (pos % 8 > 0) {
      addElementSmall(&possibleMoves, pos - 9);
      addElementSmall(&possibleMoves, pos - 1);
    }
    if (pos % 8 < 7) {
      addElementSmall(&possibleMoves, pos - 7);
      addElementSmall(&possibleMoves, pos + 1);
    }
  }
  if (pos <= 55) {
    addElementSmall(&possibleMoves, pos + 8);
    if (pos % 8 > 0) {
      addElementSmall(&possibleMoves, pos + 9);
      addElementSmall(&possibleMoves, pos - 1);
    }
    if (pos % 8 < 7) {
      addElementSmall(&possibleMoves, pos + 7);
      addElementSmall(&possibleMoves, pos + 1);
    }
  }

  for (int i = 0; i < possibleMoves.size; i++) {
    if (validateMove(board, pos, possibleMoves.array[i]) && possibleMoves.array[i] >= 0 && possibleMoves.array[i] < 64) {
      addElementSmall(endpoints, possibleMoves.array[i]);
    }
  }
}

void kMoves(FixedArray *validMoves, piece_t *board, int pos) {
  initFixedArray(validMoves);
  FixedArraySmall endpoints;
  kEndpoints(&endpoints, board, pos);
  cast(validMoves, &endpoints);
}

//    if (whiteCanCastleShort(state, move)) {
//        addElement(&validMoves, 6);
//    }
//    if (whiteCanCastleLong(state, move)) {
//        addElement(&validMoves, 2);
//    }