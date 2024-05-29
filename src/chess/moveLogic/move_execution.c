#include "move_execution.h"
#include "pawn_moves.h"

void switchPlayer(int *currentPlayer) {
    *currentPlayer = !(*currentPlayer);
}

void movePiece(piece_t *board, Move move) {
    addPiece(board, move.pieceToMove, move.endPos);
    removePiece(board, move.strtPos);
}

void executePawnMove(GameState *state, Move move) {
    if (state->currentPlayer == WHITE) {
        if (whitePawnIsOnOriginalRank(move.strtPos)) {
            state->previousMove = move.endPos;
            return;
        }
        state->previousMove = -1;
        bool isFileDifferent = move.startFile != move.endFile;
        bool isEndPosEmpty = positionIsEmpty(state->board, move.endPos);

        if (isFileDifferent && isEndPosEmpty) {
            removePiece(state->board, move.endPos-8);
        }

    } else {
        if (blackPawnIsOnOriginalRank(move.strtPos)) {
            state->previousMove = move.endPos;
            return;
        }
        state->previousMove = -1;
        bool isFileDifferent = move.startFile != move.endFile;
        bool isEndPosEmpty = positionIsEmpty(state->board, move.endPos);

        if (isFileDifferent && isEndPosEmpty) {
            removePiece(state->board, move.endPos + 8);
        }

    }
}

void executeMove(GameState *state, Move move) {
    // to be expanded for more pieces with special moves
    switch (move.pieceToMove) {
        case P:
        case p: {
            executePawnMove(state, move);
            break;
        }
        default: {
            break;
        }
    }

    movePiece(state->board, move);
    switchPlayer(&(state->currentPlayer));
}