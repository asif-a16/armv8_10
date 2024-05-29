#include "move_execution.h"

void switchPlayer(int *currentPlayer) {
    *currentPlayer = !(*currentPlayer);
}

void movePiece(piece_t *board, Move move) {
    addPiece(board, move.pieceToMove, move.endPos);
    removePiece(board, move.strtPos);
}

void executeMove(GameState *state, Move move) {
    movePiece(state->board, move);

    bool pieceMovedIsPawn = move.pieceToMove == P || move.pieceToMove == p;
    if (pieceMovedIsPawn) {
        state->previousMove = move.endPos;
    }

    switchPlayer(&(state->currentPlayer));
}