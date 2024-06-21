#include "chess_lib.h"

#include "../delays.h"
#include "utils/game_end.h"
#include "utils/my_string.h"

void initializeGameState(GameState *state) {
  int initValues[64] = {
      3, 2, 4, 1, 5, 4, 2, 3,
      0, 0, 0, 0, 0, 0, 0, 0,
      16, 16, 16, 16, 16, 16, 16, 16,
      16, 16, 16, 16, 16, 16, 16, 16,
      16, 16, 16, 16, 16, 16, 16, 16,
      16, 16, 16, 16, 16, 16, 16, 16,
      8, 8, 8, 8, 8, 8, 8, 8,
      11, 10, 12, 9, 13, 12, 10, 11};

  Move prevMove;
  prevMove.endPos = prevMove.strtPos = -1;
  prevMove.pieceToMove = x;
  state->prevPawnMove = prevMove;

  for (int i = 0; i < 64; i++) {
    wait_cycles(1);
    state->board[i] = initValues[i];
  }
  state->currentPlayer = WHITE_PLAYER;
  state->previousMove = -1;
  state->wKingHasMoved = state->bKingHasMoved = false;
  state->wHRookHasMoved = state->wARookHasMoved = state->bHRookHasMoved = state->bARookHasMoved = false;
  state->wWBishopCaptured = state->wBBishopCaptured = state->bWBishopCaptured = state->bBBishopCaptured = false;
  state->pc_knights = 4;
  wait_cycles(1);
  state->pc_bishops = 4;
  state->pc_total = 32;
  state->counter = 0;
  state->endReason = None;
  state->isVirtual = false;
  state->history_size = 0;
  for (int i = 0; i < MAX_HISTORY; i++) {
    wait_cycles(1);
    state->history[i].fen[0] = '\0';
  }
  state->pieceIsSelected = state->promotePawn = false;
  state->pieceSelectedPos = -1;
  state->extra_update[0] = 64;
  state->extra_update[1] = 64;
}

void reset_special_update_squares(GameState *state) {
  state->extra_update[0] = 64;
  state->extra_update[1] = 64;
}

void copyGameState(GameState *to, GameState *from) {
  for (int i = 0; i < 64; i++) {
    wait_cycles(1);
    to->board[i] = from->board[i];
  }
  to->currentPlayer = from->currentPlayer;
  to->previousMove = from->previousMove;
  to->wKingHasMoved = from->wKingHasMoved;
  to->bKingHasMoved = from->bKingHasMoved;
  to->wHRookHasMoved = from->wHRookHasMoved;
  to->wARookHasMoved = from->wARookHasMoved;
  to->bHRookHasMoved = from->bHRookHasMoved;
  to->bARookHasMoved = from->bARookHasMoved;
  to->wWBishopCaptured = from->wWBishopCaptured;
  to->wBBishopCaptured = from->wBBishopCaptured;
  to->bWBishopCaptured = from->bWBishopCaptured;
  to->bBBishopCaptured = from->bBBishopCaptured;
  to->pc_knights = from->pc_knights;
  wait_cycles(1);
  to->pc_bishops = from->pc_bishops;
  to->pc_total = from->pc_total;
  to->counter = from->counter;
  to->endReason = from->endReason;
  to->isVirtual = from->isVirtual;
  to->history_size = 0;
  to->pieceIsSelected = from->pieceIsSelected;
  to->promotePawn = from->promotePawn;
  to->pieceSelectedPos = from->pieceSelectedPos;
  to->prevPawnMove = from->prevPawnMove;
  for (int i = 0; i < 2; i++) {
    wait_cycles(1);
    to->extra_update[i] = from->extra_update[i];
  }
}

// Fills validmoves array with moves that don't leave the king in check
// and which can be made by the current player
void get_moves(FixedArray *validmoves, int pos, GameState *state) {
  initFixedArray(validmoves);

  if ((state->board[pos]) & 0b10000) {
    return;
  }

  bool isBlack = (state->board[pos] & 0b1000) != 0;
  bool isSameColour = isBlack == state->currentPlayer;
  if (!isSameColour) {
    return;
  }

  FixedArray possibleMoves;
  getPossibleMoves(&possibleMoves, state->board, pos, state->previousMove);

  switch (state->board[pos]) {
    case K: {
      if (whiteCanCastleShort(state)) {
        addElement(&possibleMoves, 6);
      }
      if (whiteCanCastleLong(state)) {
        addElement(&possibleMoves, 2);
      }
      break;
    }
    case k: {
      if (blackCanCastleShort(state)) {
        addElement(&possibleMoves, 62);
      }
      if (blackCanCastleLong(state)) {
        addElement(&possibleMoves, 58);
      }
      break;
    }
    default:
      break;
  }

  // executes all possible moves on virtual board and makes sure they don't leave king in check
  for (int i = 0; i < possibleMoves.size; i++) {
    wait_cycles(1);
    if (simulateAndValidateMove(state, pos, possibleMoves.array[i])) {
      addElement(validmoves, possibleMoves.array[i]);
    }
  }

  state->pieceIsSelected = true;
  state->pieceSelectedPos = pos;
}

// Sets certain flags depending on pieces that get captured
void updateStateForCapturedPieces(GameState *state, Move *move) {
  switch (state->board[move->endPos]) {
    case x:
      state->counter++;
      return;
    case B:
      if (move->endPos % 2) {
        state->wBBishopCaptured = true;
      } else
        state->wWBishopCaptured = true;
      state->pc_bishops--;
      break;
    case b:
      if (move->endPos % 2) {
        state->bWBishopCaptured = true;
      } else
        state->bBBishopCaptured = true;
      state->pc_bishops--;
      break;
    case N:
    case n:
      state->pc_knights--;
      break;
    default:
      break;
  }

  state->counter = 0;
  resetFenHistory(state);
  state->pc_total--;
}

void switchPlayer(int *currentPlayer) {
  *currentPlayer = !(*currentPlayer);
}

void movePiece(piece_t *board, Move *move) {
  addPiece(board, move->pieceToMove, move->endPos);
  removePiece(board, move->strtPos);
}

void resetBoardState(GameState *state) {
  state->pieceSelectedPos = -1;
  state->pieceIsSelected = false;
}

void executePawnMove(GameState *state, Move *move) {
  bool isFileDifferent = (((move->strtPos) % 8) != ((move->endPos) % 8));
  if (state->currentPlayer == WHITE_PLAYER) {
    if ((move->strtPos) >= 8 && (move->strtPos) < 16 && (move->endPos) >= 24 && (move->endPos) < 32) {
      state->previousMove = move->endPos;
      return;
    }
    bool isEndPosEmpty = positionIsEmpty(state->board, move->endPos);

    if (isFileDifferent && isEndPosEmpty) {
      removePiece(state->board, move->endPos - 8);
      state->extra_update[0] = move->endPos - 8;
    }

  } else {  // from black's side
    if ((move->strtPos) >= 48 && (move->strtPos) < 56 && (move->endPos) >= 32 && (move->endPos) < 40) {
      state->previousMove = move->endPos;
      return;
    }
    bool isEndPosEmpty = positionIsEmpty(state->board, move->endPos);

    if (isFileDifferent && isEndPosEmpty) {
      removePiece(state->board, move->endPos + 8);
      state->extra_update[0] = move->endPos + 8;
    }
  }

  // pawn promotion logic
  if (((move->endPos) >= 0 && (move->endPos) < 8) || ((move->endPos) >= 56 && (move->endPos) < 64)) {
    state->promotePawn = true;
    switchPlayer(&(state->currentPlayer));  // will switch back to same player after execute move
  }
}

// Promotes a pawn to the chosen piece, adjusts for black player,
//  executes the move, switches players, and resets the board state.
void promotePawn(GameState *state, int chosenPiece) {
  Move move = state->prevPawnMove;

  move.pieceToMove += chosenPiece;
  if (state->currentPlayer == BLACK_PLAYER) {
    move.pieceToMove += 8;
  }

  movePiece(state->board, &move);
  switchPlayer(&(state->currentPlayer));
  resetBoardState(state);

  state->promotePawn = false;
}

// Executes the move and updates the board, resets the FEN history depending on
// certain conditions, and switches the player.
void executeMove(int endPos, GameState *state) {
  Move move;
  move.endPos = endPos;
  move.strtPos = state->pieceSelectedPos;
  move.pieceToMove = state->board[state->pieceSelectedPos];

  updateStateForCapturedPieces(state, &move);

  switch (move.pieceToMove) {
    case P:
    case p:
      executePawnMove(state, &move);
      state->prevPawnMove = move;
      resetFenHistory(state);
      state->counter = 0;
      break;
    case K:
      state->previousMove = -1;
      if (move.endPos == 6 && !(state->wKingHasMoved || state->wHRookHasMoved)) {
        state->extra_update[0] = 7;
        state->extra_update[1] = 5;

        removePiece(state->board, 7);
        addPiece(state->board, R, 5);
      }
      if (move.endPos == 2 && !(state->wKingHasMoved || state->wARookHasMoved)) {
        state->extra_update[0] = 0;
        state->extra_update[1] = 3;

        removePiece(state->board, 0);
        addPiece(state->board, R, 3);
      }
      state->wKingHasMoved = true;
      break;
    case k:
      state->previousMove = -1;
      if (move.endPos == 62 && !(state->bKingHasMoved || state->bHRookHasMoved)) {
        state->extra_update[0] = 63;
        state->extra_update[1] = 61;

        removePiece(state->board, 63);
        addPiece(state->board, r, 61);
      }
      if (move.endPos == 58 && !(state->bKingHasMoved || state->bARookHasMoved)) {
        state->extra_update[0] = 56;
        state->extra_update[1] = 59;

        removePiece(state->board, 56);
        addPiece(state->board, r, 59);
      }
      state->bKingHasMoved = true;
      break;
    case R:
      state->previousMove = -1;
      if (move.strtPos == 7 && !state->wHRookHasMoved) {
        state->wHRookHasMoved = true;
      }
      if (move.strtPos == 0 && !state->wARookHasMoved) {
        state->wARookHasMoved = true;
      }
      break;
    case r:
      state->previousMove = -1;
      if (move.strtPos == 63 && !state->bHRookHasMoved) {
        state->bHRookHasMoved = true;
      }
      if (move.strtPos == 56 && !state->bARookHasMoved) {
        state->bARookHasMoved = true;
      }
      break;
    default:
      state->previousMove = -1;
      break;
  }
  movePiece(state->board, &move);
  switchPlayer(&(state->currentPlayer));
  resetBoardState(state);
}

// Updates the state's endReason depending on certain conditions
void updatePostMove(GameState *state) {
  hasGameEnded(state);
}