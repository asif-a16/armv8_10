#include "interface.h"
#include "board.h"
#include <stdbool.h>
#include "check.h"
#include "move_execution.h"

GameState initializeGameState() {
    GameState state;
    // state.board = initializeBoard();
    state.board = init_castling_into_check_board();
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

    while (!checkForCheckmate(&state)) {
        Move move = getValidMove(&state);
        executeMove(&state, move);
        printGameState(&state);
    }

    printf("Check and mate.\n");
    return 0;
}
