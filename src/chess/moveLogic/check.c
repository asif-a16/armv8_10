#include "check.h"
#include "get_moves.h"
#include <stdbool.h>

bool isInCheck(piece_t *board, const int *currentPlayer, int prev) {
    int opponentColour = !(*currentPlayer);
    FixedArrayLarge enemyMoves = allPossibleMoves(board, &opponentColour, prev);
    int kingPos = -1;
    for (int i = 0; i < 64; i++){
        if(*currentPlayer == 0 && board[i] == 0b0101) {
            kingPos = i;
        }
        if(*currentPlayer == 1 && board[i] == 0b1101) {
            kingPos = i;
        }
    }
    return isInLargeArray(&enemyMoves, kingPos);
}

bool hasLegalMoves(piece_t *board, int *currentPlayer, int prev) {
    return 0 == allPossibleMoves(board, currentPlayer, prev).size;
}

bool checkForCheckmate(GameState *state) {
    return false; // Placeholder
}