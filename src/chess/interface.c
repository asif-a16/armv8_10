#include "interface.h"

GameState initializeGameState();

piece_t *init_empty_boardTest() { // this is to be used by us to make custom boards
    static piece_t board[64] = {
            16, 16, 16, 16, K, 16, 16, 16,
            16, P, 16, 16, 16, 16, 16, 16,
            16, 16, 16, 16, 16, 16, 16, 16,
            16, 16, p, 16, 16, 16, 16, 16,
            16, P, 16, 16, 16, 16, 16, 16,
            16, 16, 16, 16, 16, 16, 16, 16,
            16, 16, p, 16, 16, 16, 16, 16,
            16, 16, 16, 16, k, 16, 16, 16
    };
    return board;
}

int main(void) {
    GameState state = initializeGameState();
    printGameState(&state);

    while (!hasGameEnded(&state)) {
        Move move = getValidMove(&state);
        executeMove(&state, move);
        printGameState(&state);
    }

    evaluateGameTermination(&state);

    return 0;
}

PieceCounts initialisePieceCounts() { // to be used for insufficient material ending
    PieceCounts pieces;
    pieces.total = 32;
    pieces.knights = 4;
    pieces.bishops = 4;
    return pieces;
}

GameState initializeGameState() {
    GameState state;
    PieceCounts pieces = initialisePieceCounts();

    state.board = init_empty_boardTest();
    state.currentPlayer = WHITE;
    state.previousMove = -1;
    state.wKingHasMoved = state.bKingHasMoved = false;
    state.wHRookHasMoved = state.wARookHasMoved = state.bHRookHasMoved = state.bARookHasMoved = false;
    state.wWBishopCaptured = state.wBBishopCaptured = state.bWBishopCaptured = state.bBBishopCaptured = false;
    state.pieces = pieces;
    state.counter = 0;
    state.endReason = None;
    return state;
}
