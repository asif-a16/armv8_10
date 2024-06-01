#include "checkIfThreeFoldRepetition.h"
#include <string.h>

void addPieceFEN(char *str, GameState *state);
void addCurrentPlayerFEN(char *strToAddTo, GameState *state);
void addCastlingFEN(char *strToAddTo, GameState *state);
void addEnPassantFEN(char *str, GameState *state);
void addFenPosition(FenHistory *history, const char *fen);

bool checkIfThreeFoldRepetition(GameState *state) {
    char stateString[96];
    stateString[0] = '\0';
    stateStr(state, stateString);

    addFenPosition(&state->history, stateString);
    int count = countFenOccurrences(&state->history, stateString);

    if (count >= 3) { return true; }
    return false;
}

void addFenPosition(FenHistory *history, const char *fen) {
    if (history->size < MAX_HISTORY) {
        strncpy(history->fenPositions[history->size], fen, MAX_FEN_SIZE - 1);
        history->fenPositions[history->size][MAX_FEN_SIZE - 1] = '\0';
        history->size++;
    }
}

int countFenOccurrences(const FenHistory *history, const char *fen) {
    int count = 0;
    for (int i = 0; i < history->size; i++) {
        if (strcmp(history->fenPositions[i], fen) == 0) {
            count++;
        }
    }
    return count;
}

void resetFenHistory(FenHistory *history) {
    for (int i = 0; i < history->size; i++) {
        history->fenPositions[i][0] = '\0';
    }
    history->size = 0;
}

FenHistory initializeFenHistory() {
    FenHistory history;
    history.size = 0;
    for (int i = 0; i < MAX_HISTORY; ++i) {
        history.fenPositions[i][0] = '\0';
    }
    return history;
}

char* stateStr(GameState *state, char *stateString) {
    char sep[2] = {'|', '\0'};

    addPieceFEN(stateString, state);
    strcat(stateString, sep);

    addCurrentPlayerFEN(stateString, state);
    strcat(stateString, sep);

    addCastlingFEN(stateString, state);
    strcat(stateString, sep);

    addEnPassantFEN(stateString, state);
    strcat(stateString, sep);

    return stateString;
}

void addRow(char *strToAddTo, GameState *state, int row) {
    int empty = 0;
    int offset = (row - 1) * 8;

    for (int i = 0; i < 8; ++i) {
        if (state->board[i + offset] == x) {
            empty++;
            continue;
        }
        if (empty > 0) {
            char emptyCount = (char)('0' + empty);
            char appendCharEmpty[2] = {emptyCount, '\0'};
            strcat(strToAddTo, appendCharEmpty);
            empty = 0;
        }
        char pieceChar = getPieceChar(state->board[i + offset]);
        char appendPieceChar[2] = {pieceChar, '\0'};
        strcat(strToAddTo, appendPieceChar);
    }
    if (empty > 0) {
        char emptyCount = (char)('0' + empty);
        char appendCharEmpty[2] = {emptyCount, '\0'};
        strcat(strToAddTo, appendCharEmpty);
    }
}

void addPieceFEN(char *str, GameState *state) {
    char appendChar[2] = {'|', '\0'};
    for (int row = 1; row <= 8; ++row) {
        if (row != 1) {
            strcat(str, appendChar);
        }
        addRow(str, state, row);
    }
}

void addCurrentPlayerFEN(char *strToAddTo, GameState *state) {
    char appendB[2] = {'b', '\0'};
    char appendW[2] = {'w', '\0'};
    if (state->currentPlayer) {
        strcat(strToAddTo, appendB);
    } else {
        strcat(strToAddTo, appendW);
    }
}

void addCastlingFEN(char *strToAddTo, GameState *state) {
    bool whiteCanCastleS = whiteCanCastleShort(*state); // don't remove these because they are evaluated multiple times
    bool whiteCanCastleL = whiteCanCastleLong(*state);
    bool blackCanCastleS = blackCanCastleShort(*state);
    bool blackCanCastleL = blackCanCastleLong(*state);

    if (!(whiteCanCastleL || whiteCanCastleS || blackCanCastleL || blackCanCastleS)) {
        char appendDash[2] = {'-', '\0'};
        strcat(strToAddTo, appendDash);
    }
    if (whiteCanCastleS) {
        char appendK[2] = {'K', '\0'};
        strcat(strToAddTo, appendK);
    }
    if (whiteCanCastleL) {
        char appendQ[2] = {'Q', '\0'};
        strcat(strToAddTo, appendQ);
    }
    if (blackCanCastleS) {
        char append[2] = {'k', '\0'};
        strcat(strToAddTo, append);
    }
    if (blackCanCastleL) {
        char append[2] = {'q', '\0'};
        strcat(strToAddTo, append);
    }
}

void addEnPassantFEN(char *str, GameState *state) {
    int prev = state->previousMove;
    if (prev == -1) {
        char appendDash[2] = {'-', '\0'};
        strcat(str, appendDash);
        return;
    }

    // VERY UNOPTIMISED CODE and yucky
    bool blackPawnSurround = state->board[prev - 1] == p || state->board[prev + 1] == p;

    if (state->currentPlayer == WHITE) {
        bool whitePawnSurround = state->board[prev - 1] == P || state->board[prev + 1] == P;
        if (whitePawnSurround && state->board[prev + 8] == x) {
            int rank = prev / 8 + 2;
            char file = 'a' + prev % 8;
            char rankChar = '0' + rank;
            char appendFile[2] = {file, '\0'};
            char appendRank[2] = {rankChar, '\0'};
            strcat(str, appendFile);
            strcat(str, appendRank);
        } else {
            char appendDash[2] = {'-', '\0'};
            strcat(str, appendDash);
        }
    }
    else if (blackPawnSurround && state->board[prev - 8] == x) {// code can be optimised
        int rank = prev / 8 ;
        char file = 'a' + prev % 8;
        char rankChar = '0' + rank;
        char appendFile[2] = {file, '\0'};
        char appendRank[2] = {rankChar, '\0'};
        strcat(str, appendFile);
        strcat(str, appendRank);
    } else {
        char appendDash[2] = {'-', '\0'};
        strcat(str, appendDash);
    }
}