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
        case R: {
            if (move.startFile == 'a') {
                state->wARookHasMoved = true;
            } else state->wHRookHasMoved = true;
        }
        case r: {
            if (move.startFile == 'a') {
                state->bARookHasMoved = true;
            } else state->bHRookHasMoved = true;
        }
        case K: {
            if (move.endPos == 6) {
                removePiece(state->board, 7);
                addPiece(state->board, R, 5);
                break;
            }
            if (move.endPos == 2) {
                removePiece(state->board, 0);
                addPiece(state->board, R, 3);
                break;
            }
            state->wKingHasMoved = true;
            break;
        }
        case k: {
            if (move.endPos == 62) {
                removePiece(state->board, 63);
                addPiece(state->board, r, 61);
                break;
            }
            if (move.endPos == 58) {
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

    movePiece(state->board, move);
    switchPlayer(&(state->currentPlayer));
}