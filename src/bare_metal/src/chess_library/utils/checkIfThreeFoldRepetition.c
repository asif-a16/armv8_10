#include "checkIfThreeFoldRepetition.h"

#include "my_string.h"

void addRow(char *strToAddTo, GameState *state, int row) {
  int empty = 0;
  int offset = (row - 1) * 8;

  for (int i = 0; i < 8; ++i) {
    if (state->board[i + offset] == x) {
      empty++;
      continue;
    }
    if (empty > 0) {
      char emptyCount = '0' + empty;
      char appendCharEmpty[2] = {emptyCount, '\0'};
      my_strcat(strToAddTo, appendCharEmpty);
      empty = 0;
    }
    char pieceChar = getPieceChar(state->board[i + offset]);
    char appendPieceChar[2] = {pieceChar, '\0'};
    my_strcat(strToAddTo, appendPieceChar);
  }
  if (empty > 0) {
    char emptyCount = '0' + empty;
    char appendCharEmpty[2] = {emptyCount, '\0'};
    my_strcat(strToAddTo, appendCharEmpty);
  }
}

void addFenPosition(GameState *state, char *fen) {
  if (state->history_size < MAX_HISTORY) {
    my_strncpy(state->history[state->history_size].fen, fen, MAX_FEN_SIZE - 2);
    state->history[state->history_size].fen[MAX_FEN_SIZE - 1] = '\0';
    state->history_size++;
  }
}

bool checkIfThreeFoldRepetition(GameState *state) {
  char stateString[96];
  stateString[0] = '\0';
  stateStr(state, stateString);

  addFenPosition(state, stateString);
  int count = countFenOccurrences(state, stateString);

  if (count >= 3) {
    return true;
  }
  return false;
}
int countFenOccurrences(GameState *state, const char *fen) {
  int count = 0;
  for (int i = 0; i < state->history_size; i++) {
    if (!my_strcmp(state->history[i].fen, fen)) {
      count++;
    }
  }
  return count;
}

void resetFenHistory(GameState *state) {
  for (int i = 0; i < state->history_size; i++) {
    state->history[i].fen[0] = '\0';
  }
  state->history_size = 0;
}

void addPieceFEN(char *str, GameState *state) {
  for (int row = 1; row <= 8; ++row) {
    if (row != 1) {
      my_strcat(str, "|");
    }
    addRow(str, state, row);
  }
}

void addCurrentPlayerFEN(char *strToAddTo, GameState *state) {
  if (state->currentPlayer) {
    my_strcat(strToAddTo, "b");
  } else {
    my_strcat(strToAddTo, "w");
  }
}

void addCastlingFEN(char *strToAddTo, GameState *state) {
  bool whiteCanCastleS = whiteCanCastleShort(state);  // don't remove these because they are evaluated multiple times
  bool whiteCanCastleL = whiteCanCastleLong(state);
  bool blackCanCastleS = blackCanCastleShort(state);
  bool blackCanCastleL = blackCanCastleLong(state);

  if (!(whiteCanCastleL || whiteCanCastleS || blackCanCastleL || blackCanCastleS)) {
    char appendDash[2] = {'-', '\0'};
    my_strcat(strToAddTo, appendDash);
  }
  if (whiteCanCastleS) {
    char appendK[2] = {'K', '\0'};
    my_strcat(strToAddTo, appendK);
  }
  if (whiteCanCastleL) {
    char appendQ[2] = {'Q', '\0'};
    my_strcat(strToAddTo, appendQ);
  }
  if (blackCanCastleS) {
    char append[2] = {'k', '\0'};
    my_strcat(strToAddTo, append);
  }
  if (blackCanCastleL) {
    char append[2] = {'q', '\0'};
    my_strcat(strToAddTo, append);
  }
}

void addEnPassantFEN(char *str, GameState *state) {
  int prev = state->previousMove;
  if (prev == -1) {
    my_strcat(str, "-");
    return;
  }

  bool blackPawnSurround = state->board[prev - 1] == p || state->board[prev + 1] == p;
  int rankOffset = 0;
  bool canEnPassant = false;

  if (state->currentPlayer == WHITE_PLAYER) {
    bool whitePawnSurround = state->board[prev - 1] == P || state->board[prev + 1] == P;
    if (whitePawnSurround && state->board[prev + 8] == x && state->board[prev + 16] == x) {
      rankOffset = 2;
      canEnPassant = true;
    }
  } else if (blackPawnSurround && state->board[prev - 8] == x && state->board[prev - 16] == x) {
    canEnPassant = true;
  }

  if (canEnPassant) {
    int rank = prev / 8 + rankOffset;
    char file = 'a' + prev % 8;
    char rankChar = '0' + rank;
    char appendSquare[3] = {file, rankChar, '\0'};
    my_strcat(str, appendSquare);
  } else {
    my_strcat(str, "-");
  }
}

char *stateStr(GameState *state, char *stateString) {
  addPieceFEN(stateString, state);
  my_strcat(stateString, "|");

  addCurrentPlayerFEN(stateString, state);
  my_strcat(stateString, "|");

  addCastlingFEN(stateString, state);
  my_strcat(stateString, "|");

  addEnPassantFEN(stateString, state);
  my_strcat(stateString, "|");

  return stateString;
}