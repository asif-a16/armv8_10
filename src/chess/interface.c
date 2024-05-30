#include "interface.h"

GameState initializeGameState() {
    GameState state;
    // state.board = initializeBoard();
    // state.board = init_castling_into_check_board();
    // state.board = init_pinned_Board_black();
    state.board = about_to_be_mated_board();
    state.currentPlayer = WHITE;
    state.previousMove = -1;
    state.wKingHasMoved = state.bKingHasMoved = false;
    state.wHRookHasMoved = state.wARookHasMoved = state.bHRookHasMoved = state.bARookHasMoved = false;
    state.endReason = None;
    return state;
}

int main(void) {
    GameState state = initializeGameState();
    printGameState(&state);

    while (!mate(&state)) {
        Move move = getValidMove(&state);
        executeMove(&state, move);
        printGameState(&state);
    }

    printf("Szach i mat :)\n");
    return 0;
}
