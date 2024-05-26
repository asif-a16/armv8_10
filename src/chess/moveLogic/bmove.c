//
// Created by a on 5/26/24.
//
FixedArray *bmove(piece_t *board, piece_t bishop, int pos, FixedArray *validmoves){
    int possiblemoves[] = {
        pos+9,pos+18,pos+27,pos+36,pos+45,pos+54,pos+63,
        pos-7,pos-14,pos-21,pos-28,pos-35,pos-42,pos-49,
        pos-9,pos-18,pos-27,pos-36,pos-45,pos-54,pos-63,
        pos+7,pos+14,pos+21,pos+28,pos+35,pos+42,pos+49
    };
    int NEPossibleMoves[] = {pos+9,pos+18,pos+27,pos+36,pos+45,pos+54,pos+63};
    int SEPossibleMoves[] = {pos-7,pos-14,pos-21,pos-28,pos-35,pos-42,pos-49};
    int SWPossibleMoves[] = {pos-9,pos-18,pos-27,pos-36,pos-45,pos-54,pos-63};
    int NWPossibleMoves[] = {pos+7,pos+14,pos+21,pos+28,pos+35,pos+42,pos+49};
    int isBlocked = 0;
    int i = 0;
    int temp = 0;
    while (!isBlocked && i < 8){
        temp = validMove(board,bishop,NEPossibleMoves[i]);
        switch (temp) {
            case 0: isBlocked = 1;
            case 1: addElement(validmoves,NEPossibleMoves[i]);
            case 2: addElement(validmoves,NEPossibleMoves[i]); isBlocked = 1;
        }
    }
    while (!isBlocked && i < 8){
        temp = validMove(board,bishop,SEPossibleMoves[i]);
        switch (temp) {
            case 0: isBlocked = 1;
            case 1: addElement(validmoves,SEPossibleMoves[i]);
            case 2: addElement(validmoves,SEPossibleMoves[i]); isBlocked = 1;
        }
    }
    while (!isBlocked && i < 8){
        temp = validMove(board,bishop,SWPossibleMoves[i]);
        switch (temp) {
            case 0: isBlocked = 1;
            case 1: addElement(validmoves,SWPossibleMoves[i]);
            case 2: addElement(validmoves,SWPossibleMoves[i]); isBlocked = 1;
        }
    }
    while (!isBlocked && i < 8){
        temp = validMove(board,bishop,NWPossibleMoves[i]);
        switch (temp) {
            case 0: isBlocked = 1;
            case 1: addElement(validmoves,NWPossibleMoves[i]);
            case 2: addElement(validmoves,NWPossibleMoves[i]); isBlocked = 1;
        }
    }
    return validmoves;
}