#include "interface.h"
#include "board.h"
#include <stdbool.h>
#include "check.h"
#include "move_execution.h"

GameState initializeGameState() {
    GameState state;
    state.board = initializeBoard();
    state.currentPlayer = WHITE;
    state.previousMove = -1;
    state.wKingHasMoved = state.bKingHasMoved = false;
    state.wHRookHasMoved = state.wARookHasMoved = state.bHRookHasMoved = state.bARookHasMoved = false;
    state.endReason = Undetermined;
    return state;
}

int main(void) {
    GameState state = initializeGameState();
    printGameState(&state);

    while (!checkForCheckmate(&state)) {
        Move move = getValidMove(&state);
        if (isValidMove(&state, move)) {
            executeMove(&state, move);
            printGameState(&state);
        } else {
            printf("Move is not valid\n");
        }
    }

    printf("Check and mate.\n");
    return 0;
}
