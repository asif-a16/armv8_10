#include "board.h"
#include "arrays.h"

/*
To add:
    - Pawn captures
    - En-Passant
    - Double square initial pawn push
    - Checking Checks and Stale/Check mate
    - Promotions
    - Castling
*/


int validmove(piece_t *board, piece_t piece, int pos, int *validmoves){ //Checks if the move goes to a square occupied by the same piece
    if (pos >= 0 && pos < 64) { //Checks if the move is in the boundaries
        if (piece & 0b1000) { //Checks if the piece is black
            return !((board[pos])&1<<3);
        } else {
            return ((board[pos])&3<<3);
        }
    } else {
        return 0;
    }
}

//int validmove(piece_t *board, piece_t piece, int pos, int *validmoves){
//    if (pos >= 0 && pos < 64) {
//        if (piece & 0b1000) {
//            return !(board[pos] & 0b1000);
//        } else {
//            return !(board[pos] & 0b1000);
//        }
//    } else {
//        return 0;
//    }
//}

int *move(piece_t *board, int turn){
    return 0;
}

int *wpmove(piece_t *board, piece_t pawn, int pos, int *validmoves){ //Return a list of possible moves for that singular pawn
    int possiblemoves[] = {pos+8};
    for (int i = 0; i < sizeof(possiblemoves)/sizeof(int); i++){
        if(validmove(board,pawn,possiblemoves[i], validmoves)) {addElement(validmoves,28,possiblemoves[i]);}
    }
    return validmoves;
}

int *bpmove(piece_t *board, piece_t pawn, int pos, int *validmoves){ //Return a list of possible moves for that singular pawn
    int possiblemoves[] = {pos-8};

    for (int i = 0; i < sizeof(possiblemoves)/sizeof(int); i++){
        if(validmove(board,pawn,possiblemoves[i], validmoves)) {addElement(validmoves,28,possiblemoves[i]);}
    }
    return validmoves;
}

int *nmove(piece_t *board, piece_t knight, int pos, int *validmoves){
    int possiblemoves[] = {pos+17,pos+10,pos-6,pos-15,pos-17,pos-10,pos+6,pos+15};

    for (int i = 0; i < sizeof(possiblemoves)/sizeof(int); i++){
        if(validmove(board,knight,possiblemoves[i], validmoves)) {addElement(validmoves,28,possiblemoves[i]);}
    }
    return validmoves;
}

int *rmove(piece_t *board, piece_t rook, int pos, int *validmoves){
    int possiblemoves[] = {
        pos+8,pos+16,pos+24,pos+32,pos+40,pos+48,pos+56,
        pos+1,pos+2, pos+3, pos+4, pos+5, pos+6, pos+7,
        pos-8,pos-16,pos-24,pos-32,pos-40,pos-48,pos-56,
        pos-1,pos-2, pos-3, pos-4, pos-5, pos-6, pos-7
    };

    for (int i = 0; i < sizeof(possiblemoves)/sizeof(int); i++){
        if(validmove(board,rook,possiblemoves[i], validmoves)) {addElement(validmoves,28,possiblemoves[i]);}
    }
    return validmoves;
}

int *bmove(piece_t *board, piece_t bishop, int pos, int *validmoves){
    int possiblemoves[] = {
        pos+9,pos+18,pos+27,pos+36,pos+45,pos+54,pos+63,
        pos-7,pos-14,pos-21,pos-28,pos-35,pos-42,pos-49,
        pos-9,pos-18,pos-27,pos-36,pos-45,pos-54,pos-63,
        pos+7,pos+14,pos+21,pos+28,pos+35,pos+42,pos+49
    };

    for (int i = 0; i < sizeof(possiblemoves)/sizeof(int); i++){
        if(validmove(board,bishop,possiblemoves[i], validmoves)) {addElement(validmoves,28,possiblemoves[i]);}
    }
    return validmoves;
}

int *qmove(piece_t *board, piece_t queen, int pos, int *validmoves){ //Return a list... singular queen etc.
    return mergeArrays(bmove(board,queen,pos, validmoves),rmove(board,queen,pos, validmoves));
}

int *kmove(piece_t *board, piece_t king, int pos, int *validmoves){
    int possiblemoves[] = {pos+8,pos+9,pos+1,pos-7,pos-8,pos-9,pos-1,pos+7};

    for (int i = 0; i < sizeof(possiblemoves)/sizeof(int); i++){
        if(validmove(board,king,possiblemoves[i], validmoves)) {addElement(validmoves,28,possiblemoves[i]);}
    }
    return validmoves;
}