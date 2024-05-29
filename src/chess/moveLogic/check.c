#include "check.h"
#include "get_moves.h"
#include <stdbool.h>

bool isInCheck(GameState state, Move move) {
    int currentPlayer = state.currentPlayer;
    piece_t * board = state.board;

    FixedArrayLarge enemyMoves = allPossibleMoves(board, &currentPlayer, state.previousMove);
    int kingPos = -1;
    for (int i = 0; i < 64; i++){
        if(currentPlayer == 0 && board[i] == 0b0101) {
            kingPos = i;
        }
        if(currentPlayer == 1 && board[i] == 0b1101) {
            kingPos = i;
        }
    }
    return isInLargeArray(&enemyMoves, kingPos);
}

//bool hasLegalMoves(GameState state, Move move) {
//    return 0 == allPossibleMoves(state, move).size;
//}

bool checkForCheckmate(GameState *state) {
    return false;
}