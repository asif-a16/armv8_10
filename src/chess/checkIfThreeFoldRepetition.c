#include "checkIfThreeFoldRepetition.h"
#include <string.h>

void addPieceFEN(char *str, GameState *state);
void addCurrentPlayerFEN(char *strToAddTo, GameState *state);
void addCastlingFEN(char *strToAddTo, GameState *state);
void addEnPassantFEN(char *str, GameState *state);

bool checkIfThreeFoldRepetition(GameState *state) {
    // create hash table, where key is stateString of board, and item is number of times key has been accessed
    return false;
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
    bool whiteCanCastleS;
    bool whiteCanCastleL;
    bool blackCanCastleS;
    bool blackCanCastleL;

    GameState flip = *state;
    flip.currentPlayer = !state->currentPlayer;

    if (state->currentPlayer == WHITE) {
        whiteCanCastleS = whiteCanCastleShort(*state);
        whiteCanCastleL = whiteCanCastleLong(*state);
        blackCanCastleS = blackCanCastleShort(flip);
        blackCanCastleL = blackCanCastleLong(flip);
    } else {
        whiteCanCastleS = whiteCanCastleShort(flip);
        whiteCanCastleL = whiteCanCastleLong(flip);
        blackCanCastleS = blackCanCastleShort(*state);
        blackCanCastleL = blackCanCastleLong(*state);
    }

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
        return;
    }

    if (state->currentPlayer == WHITE) {
        if (state->board[prev - 7] == P || state->board[prev - 9] == P) {
            int rank = (prev / 8) + 1;
            char file = 'a' + prev % 8;
            char appendRank[2] = {(char) rank, '\0'};
            char appendFile[2] = {file, '\0'};
            strcat(str, appendFile);
            strcat(str, appendRank);
        } else if (state->board[prev + 7] == p || state->board[prev + 9] == p) { // code can be optimised
            int rank = (prev / 8) + 1;
            char file = (char) ('a' + prev % 8);
            char appendRank[2] = {(char) rank, '\0'};
            char appendFile[2] = {file, '\0'};
            strcat(str, appendFile);
            strcat(str, appendRank);
        } else {
            char appendDash[2] = {'-', '\0'};
            strcat(str, appendDash);
            return;
        }
    }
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
    bool whiteCanCastleS;
    bool whiteCanCastleL;
    bool blackCanCastleS;
    bool blackCanCastleL;

    GameState flip = *state;
    flip.currentPlayer = !state->currentPlayer;

    if (state->currentPlayer == WHITE) {
        whiteCanCastleS = whiteCanCastleShort(*state);
        whiteCanCastleL = whiteCanCastleLong(*state);
        blackCanCastleS = blackCanCastleShort(flip);
        blackCanCastleL = blackCanCastleLong(flip);
    } else {
        whiteCanCastleS = whiteCanCastleShort(flip);
        whiteCanCastleL = whiteCanCastleLong(flip);
        blackCanCastleS = blackCanCastleShort(*state);
        blackCanCastleL = blackCanCastleLong(*state);
    }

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
            int rank = prev / 8 + 1;
            char file = 'a' + prev % 8;
            char appendRank[2] = {(char) rank, '\0'};
            char appendFile[2] = {file, '\0'};
            strcat(str, appendFile);
            strcat(str, appendRank);
        } else {
            char appendDash[2] = {'-', '\0'};
            strcat(str, appendDash);
        }
    }
    else if (blackPawnSurround && state->board[prev - 8] == x) {// code can be optimised
        int rank = prev / 8 + 1;
        char file = 'a' + prev % 8;
        char appendRank[2] = {(char) rank, '\0'};
        char appendFile[2] = {file, '\0'};
        strcat(str, appendFile);
        strcat(str, appendRank);
    } else {
        char appendDash[2] = {'-', '\0'};
        strcat(str, appendDash);
    }
}