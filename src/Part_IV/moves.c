#include "piece.h"

int *move(piece_t *board, int turn){
    TODO();
}

int *pmove(piece_t *board, piece_t p, int pos){ //Return a list of possible moves for that singular pawn
    TODO();
}

int *qmove(piece_t *board, piece_t q, int pos){ //Return a list... singular queen etc.
    TODO();
}

int *nmove(piece_t *board, piece_t n, int pos){
    TODO();
}

int *rmove(piece_t *board, piece_t r, int pos){
    TODO();
}

int *bmove(piece_t *board, piece_t b, int pos){
    TODO();
}

int *kmove(piece_t *board, piece_t b, int pos){
    TODO();
}

int validmove(piece_t *board, piece_t piece, int pos){ //Checks if the move goes to a square occupied by the same piece
    if (piece&1<<3) { //Checks if the piece is black
        return !((board[pos])&1<<3);
    } else {
        return ((board[pos])&3<<3);
    }
}