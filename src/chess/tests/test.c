#include <stdio.h>
#include <string.h>
#include "./interface.h"
#include <assert.h>
#include "test_utils.h"
#include <stdlib.h>
#include <string.h>

GameState initializeGameStateTest();
void executeAllMovesTest(GameState *state, const char* moves[], size_t num_moves);

void test_pawn_moves(void) {
    //TODO
}

void test_check_conditions(void) {
    //TODO
}

void test_checkmate_black_scholar_mate(void) {
    printf("[test_checkmate_black_scholar_mate]\n");
    GameState state = initializeGameStateTest();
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
    free(state.board);
}

void test_white_castle_short(void) {
    printf("[test_white_castle_short]\n");
    GameState state = initializeGameStateTest();
    const char* moves[] = {"e2", "e4", // white's turn
                           "e7", "e5", // black's turn
                           "f1", "c4",
                           "d7", "d6",
                           "g1", "f3",
                           "g8", "f6",
                           "e1", "g1"};
    size_t num_moves = sizeof(moves) / sizeof(moves[0]);
    executeAllMovesTest(&state, moves, num_moves);
    const char *stateString = state.history.fenPositions[state.history.size - 1];

    test_string(stateString, "RNBQ1RK1|PPPP1PPP|5N2|2B1P3|4p3|3p1n2|ppp2ppp|rnbqkb1r|b|-|-|", "white castled short FEN");
    printf("\n");
    free(state.board);
}

int main() {
    printf("\nTesting...\n\n");

    test_checkmate_black_scholar_mate();
    test_white_castle_short();
}

piece_t board_test[64] = {
        3,  2,  4,  1,   5,  4,  2,  3,
        0,  0,  0,  0,   0,  0,  0,  0,
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16,
        8,  8,  8,  8,  8,  8,  8,  8,
        11, 10, 12,  9, 13, 12, 10, 11
};

PieceCounts initialisePieceCounts() {
    PieceCounts pieces;
    pieces.total = 32;
    pieces.knights = pieces.bishops = 4;
    return pieces;
}

GameState initializeGameStateTest() {
    GameState state;

    state.board = malloc(sizeof(piece_t) * 64);
    if (state.board == NULL) {
        fprintf(stderr, "Failed to allocate memory for the board\n");
        exit(EXIT_FAILURE);
    }

    memcpy(state.board, board_test, sizeof(piece_t) * 64);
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
