#include "interface.h"

// GameState initializeGameState() {
//     GameState state;
//     // state.board = initializeBoard();
//     // state.board = init_castling_into_check_board();
//     // state.board = init_pinned_Board_black();
//     state.board = about_to_be_mated_board();
//     state.currentPlayer = WHITE;
//     state.previousMove = -1;
//     state.wKingHasMoved = state.bKingHasMoved = false;
//     state.wHRookHasMoved = state.wARookHasMoved = state.bHRookHasMoved = state.bARookHasMoved = false;
//     state.endReason = None;
//     return state;
// }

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

    state.board = initializeBoard();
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
