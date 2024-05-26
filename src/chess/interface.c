#include "board.c"
#include "moves.h"

#define WHITE 0
#define BLACK 1
#define FALSE 0
#define TRUE  1

char* getPlayerMove() {
    static char move[6];
    printf("Enter your move: ");
    scanf("%5s", move);
    return move;
}

int main(void) {
    int turn = WHITE;
    int isCheckMated = FALSE;
    int whiteCanCastle = TRUE;
    int blackCanCastle = TRUE;

    piece_t board[] = startPos;
    printBoard(board);
    printf("\n");

    while (!isCheckMated) {
        char* move = getPlayerMove();

        char startFile = move[0], endFile = move[3];
        int startRank = move[1] - '0', endRank = move[4] - '0';

        printf("going from: %c%d\n", startFile, startRank);
        printf("to: %c%d\n", endFile, endRank);
        isCheckMated = TRUE; // temp to prevent infinite loop
    }


}