#include <stdio.h>
#include <string.h>
#include "./interface.h"
#include <assert.h>
#include "test_utils.h"

GameState initializeGameState();
void executeAllMovesTest(GameState *state, const char* moves[], size_t num_moves);

void test_initial_board_setup(void) {
    //TODO
}

void test_pawn_moves(void) {
    //TODO
}

void test_check_conditions(void) {
    //TODO
}

void test_checkmate_black_scholar_mate(void) {
    printf("[test_checkmate_black_scholar_mate]\n");
    GameState state = initializeGameState();
    const char* moves[] = {"e2", "e4", // white's turn
                           "e7", "e5", // black's turn
                           "f1", "c4",
                           "d7", "d6",
                           "d1", "h5",
                           "g8", "f6",
                           "h5", "f7"};
    size_t num_moves = sizeof(moves) / sizeof(moves[0]);
    executeAllMovesTest(&state, moves, num_moves);
    const char *stateString = state.history.fenPositions[state.history.size - 1];

    test_int(state.endReason, Checkmate, "checkmate via scholar's mate");
    test_int(state.currentPlayer, BLACK, "current player is black");
    test_string(stateString, "RNB1K1NR|PPPP1PPP|8|2B1P3|4p3|3p1n2|ppp2Qpp|rnbqkb1r|b|-|-|", "scholar's mate FEN");
    printf("\n");
}

void test_castling(void) {
    //TODO
}

int main() {
    printf("\nTesting...\n\n");
    test_checkmate_black_scholar_mate();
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
    state.isVirtual = true; // for test purposes
    state.history = initializeFenHistory();
    return state;
}

void executeAllMovesTest(GameState *state, const char* moves[], size_t num_moves) {
    for (size_t i = 0; i < num_moves; i += 2) {
        if (i + 1 < num_moves) {
            Move move = getValidMoveForTest(state, moves[i], moves[i + 1]);
            executeMove(state, move);
            hasGameEnded(state);
        }
    }
}
