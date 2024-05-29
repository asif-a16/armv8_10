#include "knight_moves.h"
#include "move_validation.h"

FixedArray nmove(piece_t *board, piece_t knight, int pos) {
    FixedArray validmoves;
    initFixedArray(&validmoves);

    int possiblemoves[] = {pos+17,pos+10,pos-6,pos-15,pos-17,pos-10,pos+6,pos+15};

    for (int i = 0; i < sizeof(possiblemoves)/sizeof(int); i++){
        if(validateMove(board, knight, possiblemoves[i])) {
            if(((possiblemoves[i]%8) == ((pos%8)+1)) || ((possiblemoves[i]%8) == ((pos%8)+2)) || ((possiblemoves[i]%8) == ((pos%8)-1)) || ((possiblemoves[i]%8) == ((pos%8)-2))) {
                addElement(&validmoves, possiblemoves[i]);
            }
        }
    }
    return validmoves;
}