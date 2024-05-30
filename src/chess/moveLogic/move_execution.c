#include "move_execution.h"

void updateStateForCapturedPieces(GameState *state, Move move);

void switchPlayer(int *currentPlayer) {
    *currentPlayer = !(*currentPlayer);
}

void movePiece(piece_t *board, Move move) {
    addPiece(board, move.pieceToMove, move.endPos);
    removePiece(board, move.strtPos);
}

void executeMove(GameState *state, Move move) {
    // to be expanded for more pieces with special moves
    switch (move.pieceToMove) {
        case P:
        case p: {
            executePawnMove(state, &move);
            break;
        }
        case K: {
            if (move.endPos == 6 && !(state->wKingHasMoved || state->wHRookHasMoved)) {
                removePiece(state->board, 7);
                addPiece(state->board, R, 5);
            }
            if (move.endPos == 2 && !(state->wKingHasMoved || state->wARookHasMoved)) {
                removePiece(state->board, 0);
                addPiece(state->board, R, 3);
            }
            state->wKingHasMoved = true;
            break;
        }
        case k: {
            if (move.endPos == 62 && !(state->bKingHasMoved || state->bHRookHasMoved)) {
                removePiece(state->board, 63);
                addPiece(state->board, r, 61);
            }
            if (move.endPos == 58 && !(state->bKingHasMoved || state->bARookHasMoved)) {
                removePiece(state->board, 56);
                addPiece(state->board, r, 59);
            }
            state->bKingHasMoved = true;
            break;
        }
        case R: {
            if (move.strtPos == 7 && !state->wHRookHasMoved) { state->wHRookHasMoved = true; }
            if (move.strtPos == 0 && !state->wARookHasMoved) { state->wARookHasMoved = true; }
            break;
        }
        case r: {
            if (move.strtPos == 63 && !state->bHRookHasMoved) { state->bHRookHasMoved = true; }
            if (move.strtPos == 56 && !state->bARookHasMoved) { state->bARookHasMoved = true; }
            break;
        }
        default: {
            break;
        }
    }

    updateStateForCapturedPieces(state, move);

    movePiece(state->board, move);
    switchPlayer(&(state->currentPlayer));
}

void updateStateForCapturedPieces(GameState *state, Move move) {
    switch (state->board[move.endPos]) {
        case x:
            state->pieces.total++;
            break;
        case B: {
            if (move.endPos % 2) {
                state->wBBishopCaptured = true;
            } else state->wWBishopCaptured = true;
            state->pieces.bishops--;
            break;
        }
        case b: {
            if (move.endPos % 2) {
                state->bWBishopCaptured = true;
            } else state->bBBishopCaptured = true;
            state->pieces.bishops--;
            break;
        }
        case N:
        case n: {
            state->pieces.knights--;
        }
        default:
            break;
    }

    state->pieces.total--;
}