//
// Created by a on 5/26/24.
//
FixedArray qmove(piece_t *board, piece_t queen, int pos, FixedArray *validmoves){ //Return a list... singular queen etc.
    return mergeArrays(
        bmove(board,queen,pos, validmoves),
        rmove(board,queen,pos, validmoves)
    );
}