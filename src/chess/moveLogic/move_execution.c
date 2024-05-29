#include "move_execution.h"
#include "pawn_moves.h"

void switchPlayer(int *currentPlayer) {
    *currentPlayer = !(*currentPlayer);
}

void movePiece(piece_t *board, Move move) {
    addPiece(board, move.pieceToMove, move.endPos);
    removePiece(board, move.strtPos);
}

/*void executePawnMove(GameState *state, Move move) {
    if (state->currentPlayer == WHITE) {
        if (whitePawnIsOnOriginalRank(move.strtPos)) {
            state->previousMove = move.endPos;
        }
        if (whiteCanEnPassant())
    }
}*/

void executeMove(GameState *state, Move move) {
    movePiece(state->board, move);

    bool pieceMovedIsWhitePawn = move.pieceToMove == P;
    bool pieceMovedIsBlackPawn = move.pieceToMove == p;
    if (pieceMovedIsWhitePawn || pieceMovedIsBlackPawn) {
        state->previousMove = move.endPos;
    }

    switchPlayer(&(state->currentPlayer));
}