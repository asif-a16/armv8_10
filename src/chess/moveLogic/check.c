#include "check.h"

#include <stdbool.h>

#include "get_moves.h"

bool isPieceColorMatchingCurrentPlayer(piece_t piece, int currentPlayer);
void addKingCastlingMoves(GameState state, FixedArray *moves, piece_t piece);

bool isInCheck(GameState *state) {
  int currentPlayer = state->currentPlayer;
  int enemyPlayer = !(state->currentPlayer);
  piece_t *board = state->board;
  FixedArrayLarge enemyMoves = allEndpoints(board, enemyPlayer, state->previousMove);
  int kingPos = -1;
  for (int i = 0; i < 64; i++) {
    if ((!currentPlayer) && board[i] == K) {
      kingPos = i;
    }
    if (currentPlayer && board[i] == k) {
      kingPos = i;
    }
  }
  return isInLargeArray(&enemyMoves, kingPos);
}

bool hasLegalMoves(GameState state) {
  int currentPlayer = state.currentPlayer;
  piece_t *board = state.board;
  piece_t currentPiece;

  for (int i = 0; i < 64; i++) {
    currentPiece = board[i];
    if (currentPiece == x) continue;
    if (!isPieceColorMatchingCurrentPlayer(currentPiece, currentPlayer)) {
      continue;
    }
    FixedArray currentPiecePossibleMoves = getPossibleMoves(state.board, i, state.previousMove);
    addKingCastlingMoves(state, &currentPiecePossibleMoves, currentPiece);
    if (simulateAndValidateMove(&state, i, currentPiecePossibleMoves)) {
      return true;
    }
  }
  return false;
}

bool isPieceColorMatchingCurrentPlayer(piece_t piece, int currentPlayer) {
  bool isPieceBlack = (piece & 0b1000) != 0;
  return currentPlayer == isPieceBlack;
}

void addKingCastlingMoves(GameState state, FixedArray *moves, piece_t piece) {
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

bool simulateAndValidateMove(GameState *state, int startPos, FixedArray possibleMoves) {
  GameState tempState;
  piece_t tempBoard[64];
  Move tempMove;

  for (int j = 0; j < possibleMoves.size; j++) {
    tempState = *state;
    copyBoard(tempBoard, state->board);
    tempState.board = tempBoard;
    tempState.isVirtual = true;

    tempMove.strtPos = startPos;
    tempMove.pieceToMove = state->board[startPos];
    tempMove.endPos = possibleMoves.array[j];

    executeMove(&tempState, tempMove);
    switchPlayer(&tempState.currentPlayer);

    if (!isInCheck(&tempState)) {
      return true;
    }
  }
  return false;
}

bool simulateAndValidateMoveSingle(GameState *state, int startPos, int endpos) {
  GameState tempState;
  piece_t tempBoard[64];
  Move tempMove;

  tempState = *state;
  copyBoard(tempBoard, state->board);
  tempState.board = tempBoard;
  tempState.isVirtual = true;

  tempMove.strtPos = startPos;
  tempMove.pieceToMove = state->board[startPos];
  tempMove.endPos = endpos;

  executeMove(&tempState, tempMove);
  switchPlayer(&tempState.currentPlayer);

  if (!isInCheck(&tempState)) {
    return true;
  }

  return false;
}

void checkIfCheckmatedOrStalemateAndUpdateState(GameState *state) {
  if (hasLegalMoves(*state)) return;
  if (isInCheck(state)) {
    state->endReason++;
  }
  state->endReason++;
}