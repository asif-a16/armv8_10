#include "board.c"
#include "moves.h"

#define WHITE 0
#define BLACK 1
#define FALSE 0
#define TRUE  1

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
        isCheckMated = TRUE; // temp to prevent infinite loop
    }


}