#include "board.h"

void printBoard(piece_t *board) {
    for (int i = 0; i < 8; i++) {
        int reverseRow = 7 - i;
        printf("%d |", i);
        for (int j = 0; j < 8; j++) {
            int index = reverseRow * 8 + j;
            printf("%c", getPieceChar(board[index]));
            printf("|");
        }
        printf("\n");
    }
    printf("   ");
    for (int i = 0; i < 8; i++) {
        printf("%c|",i+'a');
    }
    printf("\n");
}