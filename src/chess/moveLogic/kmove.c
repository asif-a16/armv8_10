#include "arrays.h"
#include "board.h"

FixedArray *kmove(piece_t *board, piece_t king, int pos, FixedArray *validmoves){
    int possiblemoves[] = {pos+8,pos+9,pos+1,pos-7,pos-8,pos-9,pos-1,pos+7};

    for (int i = 0; i < sizeof(possiblemoves)/sizeof(int); i++){
        if(validMove(board,king,possiblemoves[i])) {
            addElement(validmoves,possiblemoves[i]);
        }
    }
    return validmoves;
}

int wSCastle(piece_t *board, int kingMoved, int hRookMoved){
    //  int enemyMoves[] = allPossibleMoves(board,1)
    //  return !(isInArray(enemyMoves,4) || isInArray(enemyMoves,5) || isInArray(enemyMoves,6) || kingMoved || hRookMoved)
}

int wLCastle(piece_t *board, int kingMoved, int aRookMoved){
    //  int enemyMoves[] = allPossibleMoves(board,1)
    //  return !(isInArray(enemyMoves,2) || isInArray(enemyMoves,3) || isInArray(enemyMoves,4) || kingMoved || hRookMoved)
}

int bSCastle(piece_t *board, int kingMoved, int hRookMoved){
    //  int enemyMoves[] = allPossibleMoves(board,0)
    //  return !(isInArray(enemyMoves,60) || isInArray(enemyMoves,61) || isInArray(enemyMoves,62) || kingMoved || hRookMoved)
}

int bLCastle(piece_t *board, int kingMoved, int aRookMoved){
        //  int enemyMoves[] = allPossibleMoves(board,0)
    //  return !(isInArray(enemyMoves,58) || isInArray(enemyMoves,59) || isInArray(enemyMoves,60) || kingMoved || hRookMoved)
}