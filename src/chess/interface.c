#include "interface.h"

GameState initializeGameState();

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

GameState initializeGameState() {
    GameState state;
    state.board = initializeBoard();
    state.currentPlayer = BLACK;
    state.previousMove = -1;
    state.wKingHasMoved = state.bKingHasMoved = false;
    state.wHRookHasMoved = state.wARookHasMoved = state.bHRookHasMoved = state.bARookHasMoved = false;
    state.endReason = None;
    return state;
}
