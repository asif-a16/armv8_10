#include "board.c"
#include "moves.h"
#include <string.h>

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
    int currentPlayer = WHITE;
    int isCheckmated = FALSE;
    int whiteCanCastle = TRUE;
    int blackCanCastle = TRUE;

    piece_t board[] = startPos;
    printBoard(board);
    printf("\n");

    while (!isCheckmated) {

        int pieceToMove;
        char startFile, endFile;
        int startRank, endRank;

        while (TRUE) {
            // move should be in example format a4xh7
            // which would move piece at a4 to h7
            char *move = getPlayerMove();
            printf("\n");
            startFile = move[0], endFile = move[3];
            startRank = move[1] - '0', endRank = move[4] - '0';

            int pieceToMoveIndex = (startRank - 1) * 8 + startFile - 'a';
            pieceToMove = board[pieceToMoveIndex];
            int pieceToMoveColour = pieceToMove & 0b1000;

            if (pieceToMoveColour == currentPlayer && pieceToMove != x) {
                break;
            }
        }
        printf("piece to move is %c\n", getPieceChar(pieceToMove));

        printf("going from: %c%d\n", startFile, startRank);
        printf("to: %c%d\n", endFile, endRank);
        isCheckmated = TRUE; // temp to prevent infinite loop
    }


}