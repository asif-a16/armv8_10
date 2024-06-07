#include <stdio.h>
#include <string.h>
#include "./interface.h"
#include <assert.h>

GameState initializeGameState();

void test_initial_board_setup(void) {
    //TODO
}

void test_pawn_moves(void) {
    //TODO
}

void test_check_conditions(void) {
    //TODO
}

void test_checkmate(void) {
    //TODO
}

void test_castling(void) {
    //TODO
}

int main() {
    printf("Testing...\n");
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

/*
void executeAllMoves(int *moves, int size, GameState *state) {

}*/
