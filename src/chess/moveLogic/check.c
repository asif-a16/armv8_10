#include "check.h"
#include "get_moves.h"
#include <stdbool.h>

bool isInCheck(GameState state) {
    int currentPlayer = state.currentPlayer;
    int enemyPlayer = !(state.currentPlayer);
    piece_t * board = state.board;

    // printf("bruh=====================================\n");
    // printBoard(board);
    // printf("bruh=====================================\n");
    FixedArrayMassive enemyMoves = allPossibleMoves(board, enemyPlayer, state.previousMove);
    int kingPos = -1;
    for (int i = 0; i < 64; i++){
        if((!currentPlayer) && board[i] == K) {
            kingPos = i;
        }
        if(currentPlayer && board[i] == k) {
            kingPos = i;
        }
    }
    // printArrayMassive(enemyMoves);
    return isInMassiveArray(&enemyMoves, kingPos);
}

bool hasLegalMoves(GameState state) {
    int currentPlayer = state.currentPlayer;
    piece_t *board = state.board;
    piece_t currentPiece = x;
    for (int i = 0; i < 64; i++){
        if (board[i] == x) { continue; }
        if((!currentPlayer)) {
            if (!(board[i]&0b1000)) {
                currentPiece = board[i];
            }
        } else if (currentPlayer){
            if (board[i]&0b1000) {
                currentPiece = board[i];
            }
        }

    }
}

bool mate(GameState *state) {
    int currentPlayer = state->currentPlayer;
    return false;
}