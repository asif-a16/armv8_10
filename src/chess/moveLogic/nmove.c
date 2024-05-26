//
// Created by a on 5/26/24.
//
FixedArray *nmove(piece_t *board, piece_t knight, int pos, FixedArray *validmoves) {
    int possiblemoves[] = {pos+17,pos+10,pos-6,pos-15,pos-17,pos-10,pos+6,pos+15};

    for (int i = 0; i < sizeof(possiblemoves)/sizeof(int); i++){
        if(validMove(board,knight,possiblemoves[i])) {
            addElement(validmoves,possiblemoves[i]);
        }
    }
    return validmoves;
}