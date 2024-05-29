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
            if (whiteCanCastleShort(*state, move)) {

            }
        }
        default: {
            break;
        }
    }

    movePiece(state->board, move);
    switchPlayer(&(state->currentPlayer));
}