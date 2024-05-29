#include "execute_pawn_move.h"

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

    if (pawnIsOnFinalRank(move.endPos)) {

    }
}