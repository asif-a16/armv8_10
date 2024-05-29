#include "interface.h"
#include "piece_t.h"
#include "board.h"
#include <stdbool.h>
#include "check.h"

void switchPlayer(int *currentPlayer) {
    *currentPlayer = !(*currentPlayer);
}

void movePiece(piece_t *board, Move move) {
    addPiece(board, move.pieceToMove, move.endPos);
    removePiece(board, move.strtPos);
}

GameState initializeGameState() {
    GameState state;
    state.board = initializeBoard();
    state.currentPlayer = WHITE;
    state.previousMove = -1;
    state.wKingHasMoved = state.bKingHasMoved = false;
    state.wHRookHasMoved = state.wARookHasMoved = state.bHRookHasMoved = state.bARookHasMoved = false;
    return state;
}

void executeMove(GameState *state, Move move) {
    movePiece(state->board, move);

    bool pieceMovedIsPawn = move.pieceToMove == P || move.pieceToMove == p;
    if (pieceMovedIsPawn) {
        state->previousMove = move.endPos;
    }

    switchPlayer(&(state->currentPlayer));
}

int main(void) {
    GameState state = initializeGameState();
    printGameState(&state);

    while (!checkForCheckmate(&state)) {
        Move move = getValidMove(&state);
        if (isValidMove(&state, move)) {
            executeMove(&state, move);
            printGameState(&state);
        } else {
            printf("Move is not valid\n");
        }
    }

    printf("Check and mate dawg.\n");
    return 0;
}
