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

int calculatePos(int rank, char file) {
    return (rank - 1) * 8 + file - 'a';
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

        int pieceToMove, pieceToMoveIndex;
        char startFile, endFile;
        int startRank, endRank;

        while (TRUE) { // will keep prompting for move until valid move provided
            // move should be in example format a4xh8
            // which would move piece at a4 to h8
            char *move = getPlayerMove();
            printf("\n");
            startFile = move[0], endFile = move[3];
            startRank = move[1] - '0', endRank = move[4] - '0';

            pieceToMoveIndex = calculatePos(startRank, startFile);
            pieceToMove = board[pieceToMoveIndex];
            int pieceToMoveColour = pieceToMove & 0b1000;

            if (pieceToMoveColour == currentPlayer && pieceToMove != x) {
                break;
            }
        }


        int endPos = calculatePos(endRank, endFile);
        int testPossibleMoves[] = {9};

        /*switch (pieceToMove) {
            case P: {
                int *wpmoveArr = wpmove(board, pieceToMove, pieceToMoveIndex, testPossibleMoves);
//                int size = sizeof(wpmoveArr) / sizeof(wpmoveArr[0]);
                if (isInArray(wpmoveArr, 4, endPos)) {
                    // movePieceToPosition(startPos, endPos);
                }
            }
        }*/

        printf("piece to move is %c\n", getPieceChar(pieceToMove));
        printf("going from: %c%d\n", startFile, startRank);
        printf("to: %c%d\n", endFile, endRank);
        printf("start position is: %d\n", pieceToMoveIndex);
        isCheckmated = TRUE; // temp to prevent infinite loop
    }


}