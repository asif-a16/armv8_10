#include "check.h"
#include "get_moves.h"
#include <stdbool.h>

bool isInCheck(GameState state) {
    int currentPlayer = state.currentPlayer;
    int enemyPlayer = !(state.currentPlayer);
    piece_t * board = state.board;

    FixedArrayMassive enemyMoves = allPossibleMoves(board, &enemyPlayer, state.previousMove);
    int kingPos = -1;
    for (int i = 0; i < 64; i++){
        if((!currentPlayer) && board[i] == K) {
            kingPos = i;
        }
        if(currentPlayer && board[i] == k) {
            kingPos = i;
        }
    }
    for (int i = 0; i < enemyMoves.size; i++) {
        printf("")
    }
    return isInMassiveArray(&enemyMoves, kingPos);
}

//bool hasLegalMoves(GameState state, Move move) {
//    return 0 == allPossibleMoves(state, move).size;
//}

bool checkForCheckmate(GameState *state) {
    return false;
}