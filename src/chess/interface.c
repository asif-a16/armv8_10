#include "interface.h"
#include <locale.h>

GameState initializeGameState();

// Terminal chess game
int main(void) {
    setlocale(LC_ALL, "");

#ifdef _WIN32
    _setmode(_fileno(stdout), _O_U16TEXT);
#endif

    GameState state = initializeGameState();
    while (!hasGameEnded(&state)) {
        Move move = getValidMove(&state);
        executeMove(&state, move);
    }
    evaluateGameTermination(&state);
    char *stateString = state.history.fenPositions[state.history.size - 1];
    wprintf(L"\nCurrent state: %hs\n\n", stateString);

    return 0;
}

PieceCounts initialisePieceCounts() {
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
