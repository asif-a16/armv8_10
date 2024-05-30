#include "interface.h"

GameState initializeGameState();

int main(void) {
    GameState state = initializeGameState();
    printGameState(&state);

    while (!isInCheckmate(&state)) {
        Move move = getValidMove(&state);
        executeMove(&state, move);
        printGameState(&state);
    }

    switch (state.endReason) {
        case Checkmate:
            printf("GGEZ lil bro\n");
            break;
        case Stalemate:
            printf("NOOOOOOOO HOW DID I STALEMATE THAT\n");
            break;
        default:
            break;
    }
    return 0;
}

GameState initializeGameState() {
    GameState state;
    state.board = initializeBoard();
//    state.board = init_whiteCanCheckmateH5xF7_Board();
//     state.board = init_castling_into_check_board();
//     state.board = init_pinned_Board_black();
    state.currentPlayer = WHITE;
    state.previousMove = -1;
    state.wKingHasMoved = state.bKingHasMoved = false;
    state.wHRookHasMoved = state.wARookHasMoved = state.bHRookHasMoved = state.bARookHasMoved = false;
    state.endReason = None;
    return state;
}
