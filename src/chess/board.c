#include "board.h"

void printBoard(piece_t *board) {
    printf("  |");
    for (int i = 0; i < 8; i++) {
        printf("%c|",i+'a');
    }
    printf("\n  ⊥");
    for (int i = 0; i < 8; i++) {
        printf("_⊥");
    }
    printf("\n");

    for (int i = 0; i < 8*2; i++) {
        if (i%2 == 0 && i != 0) {
            printf("--+");
            for (int j = 0; j < 8; j++) {
                printf("-+");
            }
            printf("--");
            printf("\n");
        } else if (i == 0) {
            continue;
        } else {
            int reverseRow = 7 - i/2;
            printf("%d |", 7-i/2+1);
            for (int j = 0; j < 8; j++) {
                int index = reverseRow * 8 + j;
                printf("%c", getPieceChar(board[index]));
                printf("|");
            }
            printf(" %d", 7-i/2+1);
            printf("\n");
        }
    }
    printf("  T");
    for (int i = 0; i < 8; i++) {
        printf("‾T");
    }
    printf("\n  |");
    for (int i = 0; i < 8; i++) {
        printf("%c|",i+'a');
    }
    printf("\n");
}