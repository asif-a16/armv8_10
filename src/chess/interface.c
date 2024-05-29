#include "interface.h"
#include "piece_t.h"
#include "board.h"
#include <stdbool.h>

char* getPlayerMove() {
    static char move[6];
    printf("Enter your move: ");
    scanf("%5s", move);

    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
    return move;
}

void switchPlayer(int *currentPlayer) {
    *currentPlayer = !(*currentPlayer);
}

int calculatePos(int rank, char file) {
    return (rank - 1) * 8 + file - 'a';
}

bool isFileInBoard(char file) {
    return file >= 'a' && file <= 'h';
}

bool isRankInBoard(int rank) {
    return rank >= 1 && rank <= 8;
}

Move getValidMove(const piece_t *board, const int *currentPlayer) {
    Move moveResult;
    int pieceToMove;
    char startFile, endFile;
    int startRank, endRank;

    while (true) {
        char *move = getPlayerMove();
        printf("\n");

        startFile = move[0];
        endFile = move[3];
        startRank = move[1] - '0';
        endRank = move[4] - '0';

        //  printf("start file: %c\n",startFile);
        //  printf("end file  : %c\n",endFile);
        //  printf("start rank: %d\n",startRank);
        //  printf("end rank  : %d\n",endRank);

        if (!(isFileInBoard(startFile) && isFileInBoard(endFile)
         && isRankInBoard(startRank) && isRankInBoard(endRank))) {
            printf("bruh please give valid range\n\n");
            continue;
        }
        

        moveResult.strtPos = calculatePos(startRank, startFile);
        moveResult.endPos = calculatePos(endRank, endFile);

        pieceToMove = board[moveResult.strtPos];

        if (pieceToMove & 0b10000) { // piece to move is empty
            printf("bro theres nothing there to move\n\n");
            continue;
        }

        bool isBlack = (pieceToMove & 0b1000) != 0;
        bool isSameColour = isBlack == *currentPlayer;

        if (isSameColour) {
            moveResult.pieceToMove = pieceToMove;
            moveResult.startFile = startFile;
            moveResult.endFile = endFile;
            moveResult.startRank = startRank;
            moveResult.endRank = endRank;
            return moveResult;//problemmmmmmmmmmmmmmmmmmmmmmmmmmmmmm
        }
        printf("Must select your own piece\n\n");
    }
}

void movePiece(piece_t *board, Move move) {
    addPiece(board, move.pieceToMove, move.endPos);
    removePiece(board, move.strtPos);
}

int main(void) {
    int currentPlayer = WHITE;
    int previousMove = -1;
    int *prevMovPtr = &previousMove;
    int *currentPlayerPtr = &currentPlayer;
    int isCheckmated = false;
    bool wKingHasMoved, bKingHasMoved, wHRookHasMoved, wARookHasMoved, bHRookHasMoved, bARookHasMoved = false;
    // ^^^ Make sure to update these iff the player moves the according piece. If anything moves to/from a1, wARookHasMoved will be true, etc. for all starting squares of those pieces

    piece_t board[] = newBoard;
    printBoard(board);
    printf("\n");

    while (!isCheckmated) {
        Move pMove = getValidMove(board, currentPlayerPtr);


        bool isMoveValid = validMove(board, pMove.pieceToMove, pMove.endPos);

       if (isMoveValid) {
           FixedArray possibleMoves = getMoves(board, pMove.pieceToMove, pMove.strtPos, *prevMovPtr);

           printf("Possible Moves ");
           printArray(&possibleMoves); // testing

           if (isInArray(&possibleMoves, pMove.endPos)) { // this is only for test purposes to see board updating, remove or change later
               movePiece(board, pMove);
               bool pieceMovedIsPawn = pMove.pieceToMove == P || pMove.pieceToMove == p;
               if (pieceMovedIsPawn) {
                   *prevMovPtr = pMove.endPos;
               }
               printBoard(board);
               switchPlayer(currentPlayerPtr);
           }
           continue;
       } else {
           printf("Move is not valid\n");
           continue;
       };

        printf("piece to move is %c\n", getPieceChar(pMove.pieceToMove));
        printf("going from: %c%d\n", pMove.startFile, pMove.startRank);
        printf("to: %c%d\n", pMove.endFile, pMove.endRank);
        printf("start position is: %d\n", pMove.strtPos);
        isCheckmated = true; // temp to prevent infinite loop
    }


}
