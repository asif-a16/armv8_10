#include "king_moves.h"
#include "move_validation.h"
#include <stdbool.h>

FixedArray allPossibleKingMoves(piece_t *board, piece_t king, int pos) {
    FixedArray validMoves;
    initFixedArray(&validMoves);

    int possibleMoves[] = {pos + 8, pos + 9, pos + 1, pos - 7, pos - 8, pos - 9, pos - 1, pos + 7};

    for (int i = 0; i < sizeof(possibleMoves) / sizeof(int); i++){
        if(validateMove(board, king, possibleMoves[i])) {
            addElement(&validMoves, possibleMoves[i]);
        }
    }
    return validMoves;
}

//All castle functions return true/false, unlike everything else that returns all possible moves

//bool wSCastle(piece_t *board, int kingMoved, int hRookMoved) {
//    int enemyMoves[] = allPossibleMoves(board,1);
//    if (!(isInArray(enemyMoves,4) || isInArray(enemyMoves,5) || isInArray(enemyMoves,6) || kingMoved || hRookMoved)) {
//        return (board[5] == 16 && board[6] == 16);
//    } else { return false; }
//}
//
//
//bool wLCastle(piece_t *board, int kingMoved, int aRookMoved) {
//      int enemyMoves[] = allPossibleMoves(board,1);
//      if (!(isInArray(enemyMoves,2) || isInArray(enemyMoves,3) || isInArray(enemyMoves,4) || kingMoved || hRookMoved)){
//          return (board[1] == 16 && board[2] == 16 && board[3] == 16);
//      } else { return false; }
//}
//
//
//bool bSCastle(piece_t *board, int kingMoved, int hRookMoved) {
//      int enemyMoves[] = allPossibleMoves(board,0);
//      if (!(isInArray(enemyMoves,60) || isInArray(enemyMoves,61) || isInArray(enemyMoves,62) || kingMoved || hRookMoved)){
//          return (board[61] == 16 && board[62] == 16);
//      } else { return false; }
//}
//
//bool bLCastle(piece_t *board, int kingMoved, int aRookMoved) {
//      int enemyMoves[] = allPossibleMoves(board,0);
//      if (!(isInArray(enemyMoves,58) || isInArray(enemyMoves,59) || isInArray(enemyMoves,60) || kingMoved || hRookMoved)){
//          return (board[57] == 16 && board[58] == 16 && board[59] == 16);
//      } else { return false; }
//}