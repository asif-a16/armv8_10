#include "piece.h"
/*
To add:
    - Pawn captures
    - En-Passant
    - Double square initial pawn push
    - Checking Checks and Stale/Check mate
    - Promotions
    - Castling
*/


int *move(piece_t *board, int turn){
    return 0;
}

int *wpmove(piece_t *board, piece_t pawn, int pos){ //Return a list of possible moves for that singular pawn
    int possiblemoves[] = {pos+8};
    int validmoves[] = {};
    for (int i = 0; i < sizeof(possiblemoves); i++){
    //    if(validmove(board,pawn,possiblemoves[i])) {validmoves = validmoves + possiblemoves[i];}
    }
    return validmoves;
}

int *bpmove(piece_t *board, piece_t pawn, int pos){ //Return a list of possible moves for that singular pawn
    int possiblemoves[] = {pos-8};
    int validmoves[] = {};
    for (int i = 0; i < sizeof(possiblemoves); i++){
    //    if(validmove(board,pawn,possiblemoves[i])) {validmoves = validmoves + possiblemoves[i];}
    }
    return validmoves;
}

int *qmove(piece_t *board, piece_t queen, int pos){ //Return a list... singular queen etc.
    return 0; //Change the 0 in the return statement to (rmove(board,queen,pos) + bmove(board,queen,pos))
}

int *nmove(piece_t *board, piece_t knight, int pos){
    int possiblemoves[] = {pos+17,pos+10,pos-6,pos-15,pos-17,pos-10,pos+6,pos+15};
    int validmoves[] = {};
    for (int i = 0; i < sizeof(possiblemoves); i++){
    //    if(validmove(board,pawn,possiblemoves[i])) {validmoves = validmoves + possiblemoves[i];}
    }
    return validmoves;
}

int *rmove(piece_t *board, piece_t rook, int pos){
    int possiblemoves[] = {
        pos+8,pos+16,pos+24,pos+32,pos+40,pos+48,pos+56,
        pos+1,pos+2, pos+3, pos+4, pos+5, pos+6, pos+7,
        pos-8,pos-16,pos-24,pos-32,pos-40,pos-48,pos-56,
        pos-1,pos-2, pos-3, pos-4, pos-5, pos-6, pos-7
    };
    int validmoves[] = {};
    for (int i = 0; i < sizeof(possiblemoves); i++){
    //    if(validmove(board,pawn,possiblemoves[i])) {validmoves = validmoves + possiblemoves[i];}
    }
    return validmoves;
}

int *bmove(piece_t *board, piece_t bishop, int pos){
    int possiblemoves[] = {
        pos+9,pos+18,pos+27,pos+36,pos+45,pos+54,pos+63,
        pos-7,pos-14,pos-21,pos-28,pos-35,pos-42,pos-49,
        pos-9,pos-18,pos-27,pos-36,pos-45,pos-54,pos-63,
        pos+7,pos+14,pos+21,pos+28,pos+35,pos+42,pos+49
    };
    int validmoves[] = {};
    for (int i = 0; i < sizeof(possiblemoves); i++){
    //    if(validmove(board,pawn,possiblemoves[i])) {validmoves = validmoves + possiblemoves[i];}
    }
    return validmoves;
}

int *kmove(piece_t *board, piece_t king, int pos){
    int possiblemoves[] = {pos+8,pos+9,pos+1,pos-7,pos-8,pos-9,pos-1,pos+7};
    int validmoves[] = {};
    for (int i = 0; i < sizeof(possiblemoves); i++){
    //    if(validmove(board,pawn,possiblemoves[i])) {validmoves = validmoves + possiblemoves[i];}
    }
    return validmoves;
}

int validmove(piece_t *board, piece_t piece, int pos){ //Checks if the move goes to a square occupied by the same piece
    if ((pos < 64) && (pos > -1)) { //Checks if the move is in the boundaries
        if (piece&1<<3) { //Checks if the piece is black
            return !((board[pos])&1<<3);
        } else {
            return ((board[pos])&3<<3);
        }
    } else {
        return 0;
    }
}