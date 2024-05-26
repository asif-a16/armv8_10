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
    // Use #DEFINE for these.
    // otherwise make is sadge :(

    piece_t board[] = startPos;
    printBoard(board);

    while (!isCheckMated) {
        char* move = getPlayerMove();
        printf("move is: %s\n", move);
        isCheckMated = TRUE; // temp to prevent infinite loop
    }


}