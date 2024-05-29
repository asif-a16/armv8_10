#include "move_execution.h"
#include "execute_pawn_move.h"
#include "king_moves.h"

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
                break;
            }
            if (move.endPos == 2 && !(state->wKingHasMoved || state->wARookHasMoved)) {
                removePiece(state->board, 0);
                addPiece(state->board, R, 3);
                break;
            }
            state->wKingHasMoved = true;
            break;
        }
        case k: {
            if (move.endPos == 62 && !(state->bKingHasMoved || state->bHRookHasMoved)) {
                removePiece(state->board, 63);
                addPiece(state->board, r, 61);
                break;
            }
            if (move.endPos == 58 && !(state->bKingHasMoved || state->bARookHasMoved)) {
                removePiece(state->board, 56);
                addPiece(state->board, r, 59);
                break;
            }
            state->bKingHasMoved = true;
            break;
        }
        default: {
            break;
        }
    }
    if (move.endPos == 0 || move.strtPos == 0)   { state->wARookHasMoved = true; }
    if (move.endPos == 7 || move.strtPos == 7)   { state->wHRookHasMoved = true; }
    if (move.endPos == 56 || move.strtPos == 56) { state->bARookHasMoved = true; }
    if (move.endPos == 63 || move.strtPos == 63) { state->bHRookHasMoved = true; }
    movePiece(state->board, move);
    switchPlayer(&(state->currentPlayer));
}