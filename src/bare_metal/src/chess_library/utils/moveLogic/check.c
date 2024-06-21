#include "check.h"

#include <stdbool.h>

#include "../../../delays.h"
#include "../../chess_lib.h"
#include "get_moves.h"

bool isPieceColorMatchingCurrentPlayer(piece_t piece, int currentPlayer);
void addKingCastlingMoves(GameState *state, FixedArray *moves, piece_t piece);

bool isInCheck(GameState *state) {
  int currentPlayer = state->currentPlayer;
  int enemyPlayer = !(state->currentPlayer);
  piece_t *board = state->board;
  FixedArrayLarge enemyMoves;
  allEndpoints(&enemyMoves, board, enemyPlayer, state->previousMove);
  int kingPos = -1;
  for (int i = 0; i < 64; i++) {
    wait_cycles(1);
    if ((!currentPlayer) && board[i] == K) {
      kingPos = i;
    }
    if (currentPlayer && board[i] == k) {
      kingPos = i;
    }
  }

  return isInLargeArray(&enemyMoves, kingPos);
}

bool hasLegalMoves(GameState *state) {
  int currentPlayer = state->currentPlayer;
  piece_t *board = state->board;
  piece_t currentPiece;

  for (int i = 0; i < 64; i++) {
    wait_cycles(1);
    currentPiece = board[i];
    if (currentPiece == x) continue;
    if (!isPieceColorMatchingCurrentPlayer(currentPiece, currentPlayer)) {
      continue;
    }
    FixedArray currentPiecePossibleMoves;
    getPossibleMoves(&currentPiecePossibleMoves, state->board, i, state->previousMove);
    addKingCastlingMoves(state, &currentPiecePossibleMoves, currentPiece);

    if (simulateAndValidateMoves(state, i, &currentPiecePossibleMoves)) {
      return true;
    }
  }
  return false;
}

void getLegalMoves(GameState *state, FixedArrayLarge *enemyMoves) {
  initFixedArrayLarge(enemyMoves);
  int currentPlayer = state->currentPlayer;
  piece_t *board = state->board;

  for (int i = 0; i < 64; i++) {
    wait_cycles(1);
    piece_t currentPiece = board[i];
    if (currentPiece == x) continue;
    if (!isPieceColorMatchingCurrentPlayer(currentPiece, currentPlayer)) {
      continue;
    }
    FixedArray currentPiecePossibleMoves;
    getPossibleMoves(&currentPiecePossibleMoves, state->board, i, state->previousMove);
    addKingCastlingMoves(state, &currentPiecePossibleMoves, currentPiece);
    if (simulateAndValidateMoves(state, i, &currentPiecePossibleMoves)) {
      addElementLarge(enemyMoves, i);
    }
  }
}

bool isPieceColorMatchingCurrentPlayer(piece_t piece, int currentPlayer) {
  bool isPieceBlack = (piece & 0b1000) != 0;
  return currentPlayer == isPieceBlack;
}

void addKingCastlingMoves(GameState *state, FixedArray *moves, piece_t piece) {
  switch (piece) {
    case K: {
      if (whiteCanCastleShort(state)) {
        addElement(moves, 6);
      }
      if (whiteCanCastleLong(state)) {
        addElement(moves, 2);
      }
      break;
    }
    case k: {
      if (blackCanCastleShort(state)) {
        addElement(moves, 62);
      }
      if (blackCanCastleLong(state)) {
        addElement(moves, 58);
      }
      break;
    }
    default:
      break;
  }
}

// Simulates all positions to which a piece can move to and returns true if a
// position doesn't leave the king in check
bool simulateAndValidateMoves(GameState *state, int startPos, FixedArray *possibleMoves) {
  for (int j = 0; j < possibleMoves->size; j++) {
    if (simulateAndValidateMove(state, startPos, possibleMoves->array[j])) {
      return true;
    }
  }
  return false;
}

// returns whether or not the move leaves the king in check
bool simulateAndValidateMove(GameState *state, int startPos, int endpos) {
  GameState tempState;
  copyGameState(&tempState, state);
  tempState.isVirtual = true;
  tempState.pieceSelectedPos = startPos;

  executeMove(endpos, &tempState);
  switchPlayer(&tempState.currentPlayer);

  return !isInCheck(&tempState);
}

void checkIfCheckmatedOrStalemateAndUpdateState(GameState *state) {
  bool hasmoves = hasLegalMoves(state);
  bool incheck = isInCheck(state);

  if (incheck && !hasmoves) {
    state->endReason = Checkmate;
  } else if (!incheck && !hasmoves) {
    state->endReason = Stalemate;
  }
}