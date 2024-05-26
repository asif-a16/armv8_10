#include <stdio.h>
#include "board.h"
#include "moves.h"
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

void printBoard(piece_t *board) {
    for (int i = 0; i < 8; i++) {
        int reverseRow = 7 - i;
        for (int j = 0; j < 8; j++) {
            int index = reverseRow * 8 + j;
            printf("%c", getPieceChar(board[index]));
            printf(",");
        }
        printf("\n");
    }
}