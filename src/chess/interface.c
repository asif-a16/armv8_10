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

    state.board = about_to_be_mated_board();
    state.currentPlayer = WHITE;
    state.previousMove = -1;
    state.wKingHasMoved = state.bKingHasMoved = false;
    state.wHRookHasMoved = state.wARookHasMoved = state.bHRookHasMoved = state.bARookHasMoved = false;
    state.wWBishopCaptured = state.wBBishopCaptured = state.bWBishopCaptured = state.bBBishopCaptured = false;
    state.pieces = pieces;
    state.wCanEnPassant = state.bCanEnPassant = false;
    state.whiteEnPassantPos = state.blackEnPassantPos = -1;
    state.counter = 0;
    state.endReason = None;
    return state;
}
