#include "board.h"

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