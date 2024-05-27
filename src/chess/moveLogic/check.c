#include "arrays.h"
#include "board.h"
#include "get_moves.c"

int inCheck(piece_t *board, int currentPlayer){
    //int enemyMoves[] = allPossibleMoves(board,!currentPlayer);
    //int kingPos = -1;
    //for (int i = 0; i < 64; i++){
    //    if(currentPlayer == 0 && board[i]==0b0101){
    //        kingPos = i;
    //    }
    //    if(currentPlayer == 1 && board[i]==0b1101){
    //        kingPos = i;
    //    }
    //}
    //return (isInArray(enemyMoves,kingPos));
    return 0; //TEMPORARY LINE PLEASE DELETE AFTER YOU'RE DONE
}

int isCheckated(piece_t *board, int currentPlayer){
    // return (0 == sizeof(allPossibleMoves(board,currentplayer)))
}

FixedArrayLarge allPossibleMoves(piece_t *board, int *currentPlayer, int prev) {
    FixedArrayLarge allMovesPossible;
    initFixedArrayLarge(&allMovesPossible);

    for (int i = 0; i < FULL_BOARD_SIZE; i++) {
        int currentPiece = board[i];
        bool isSameColour = currentPiece & (0b0111 + *currentPlayer);
        if (isSameColour) {
            FixedArray movesPossibleForCurrentPiece =
             getMoves(board, currentPiece, i, prev);

            arrayUnion(&allMovesPossible, &movesPossibleForCurrentPiece);
        }
        
    }
    return allMovesPossible;
}