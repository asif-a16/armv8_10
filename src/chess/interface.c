#include "interface.h"

GameState initializeGameState() {
    GameState state;
    state.board = initializeBoard();
    // state.board = init_castling_into_check_board();
    // state.board = init_pinned_Board_black();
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

    if (state.endReason == Checkmate){
        printf("GGEZ lil bro");
    } else if (state.endReason == Stalemate){
        printf("NOOOOOOOO HOW DID I STALEMATE THAT");
    }
    return 0;
}
