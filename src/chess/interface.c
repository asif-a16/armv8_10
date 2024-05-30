#include "interface.h"

piece_t *whiteCanCheckmate() { // this is a test board, it will be deleted
    static piece_t board[64] = {
            3,  2,  4,  16,   5,  4,  2,  3,
            0,  0,  0,  0,   16,  0,  0,  0,
            16, 16, 16, 16, 16, 16, 16, 16,
            16, 16, 4, 16, 16, 16, 16, 16,
            16, 16, 16, 16, 8, 16, 16, 1,
            16, 16, 16, 8, 16, 16, 16, 16,
            8,  8,  8,  16,  16,  8,  8,  8,
            11, 10, 12,  9, 13, 12, 10, 11
    };
    return board;
}

GameState initializeGameState() {
    GameState state;
    state.board = whiteCanCheckmate();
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

    while (!isInCheckmate(&state)) {
        Move move = getValidMove(&state);
        executeMove(&state, move);
        printGameState(&state);
    }

    switch (state.endReason) {
        case Checkmate:
            printf("GGEZ lil bro");
            break;
        case Stalemate:
            printf("NOOOOOOOO HOW DID I STALEMATE THAT");
            break;
        default:
            break;

    }

    return 0;
}
