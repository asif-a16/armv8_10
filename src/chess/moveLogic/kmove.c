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