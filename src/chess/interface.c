#include "interface.h"

GameState initializeGameState();

int main(void) {
    GameState state = initializeGameState();
    while (!hasGameEnded(&state)) {
        Move move = getValidMove(&state);
        executeMove(&state, move);
    }
    evaluateGameTermination(&state);

    return 0;
}

PieceCounts initialisePieceCounts() { // to be used for insufficient material ending
    PieceCounts pieces;
    pieces.total = 32;
    pieces.knights = pieces.bishops = 4;
    return pieces;
}

GameState initializeGameState() {
    GameState state;

    state.board = initializeBoard();
    state.currentPlayer = WHITE;
    state.previousMove = -1;
    state.wKingHasMoved = state.bKingHasMoved = false;
    state.wHRookHasMoved = state.wARookHasMoved = state.bHRookHasMoved = state.bARookHasMoved = false;
    state.wWBishopCaptured = state.wBBishopCaptured = state.bWBishopCaptured = state.bBBishopCaptured = false;
    state.pieces = initialisePieceCounts();
    state.counter = 0;
    state.endReason = None;
    state.isVirtual = false;
    state.history = initializeFenHistory();
    return state;
}
