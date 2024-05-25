#include <stdio.h>
#include "piece.h"
#define WHITE 0
#define BLACK 1
#define FALSE 0
#define TRUE  1
#define startPos {          \
     3, 2, 4, 1, 5, 4, 2, 3,\
     0, 0, 0, 0, 0, 0, 0, 0,\
    16,16,16,16,16,16,16,16,\
    16,16,16,16,16,16,16,16,\
    16,16,16,16,16,16,16,16,\
    16,16,16,16,16,16,16,16,\
     8, 8, 8, 8, 8, 8, 8, 8,\
    11,10,12, 9,13,12,10,11 \
}


void printBoard(piece_t *board){
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 8; j++){
            printf("%c",pieceChar(board[((56 - (i * 8)) + j)]));
            printf(",");
        }
        printf("\n");
    }
}

int main(void){
    int turn = WHITE;
    int mate = FALSE;
    int isWhiteCastled = FALSE;
    int isBlackCastled = FALSE;
    piece_t board[] = startPos;
    printBoard(board);
    while(mate == FALSE){
        if (turn == WHITE) { turn = BLACK; } else { turn = WHITE; }
    }
}