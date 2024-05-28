#include "board.c"
#include <stdbool.h>
#include "moveLogic/move_validation.h"
#include "moveLogic/get_moves.h"

//typedef struct {
//    int strtPos;
//    int endPos;
//    piece_t pieceToMove;
//} Move;

#define WHITE 0
#define BLACK 1

char* getPlayerMove() {
    static char move[6];
    printf("Enter your move: ");
    scanf("%5s", move);
    return move;
}

int calculatePos(int rank, char file) {
    return (rank - 1) * 8 + file - 'a';
}

//Move getValidMove(piece_t *board, int *currentPlayer) {
//    Move moveResult;
//    int pieceToMove, pieceToMoveColour;
//    char startFile, endFile;
//    int startRank, endRank;
//
//    while (true) {
//        char *move = getPlayerMove();
//        printf("\n");
//
//        startFile = move[0];
//        endFile = move[3];
//        startRank = move[1] - '0';
//        endRank = move[4] - '0';
//
//        moveResult.strtPos = calculatePos(startRank, startFile);
//        moveResult.endPos = calculatePos(endRank, endFile);
//
//        pieceToMove = board[moveResult.strtPos];
//        pieceToMoveColour = pieceToMove & 0b1000;
//
//        if (pieceToMoveColour == *currentPlayer && pieceToMove != x) {
//            moveResult.pieceToMove = pieceToMove;
//            break;
//        } else {
//            printf("Invalid move\n");
//        }
//    }
//    return moveResult;
//}

int main(void) {
    int currentPlayer = WHITE;
    int isCheckmated = false;
    int wKingHasMoved, bKingHasMoved, wHRookHasMoved, wARookHasMoved, bHRookHasMoved, bARookHasMoved = false;
    // ^^^ Make sure to update these iff the player moves the according piece. If anything moves to/from a1, wARookHasMoved will be true, etc. for all starting squares of those pieces

    piece_t board[] = startPos;
    printBoard(board);
    printf("\n");

    while (!isCheckmated) {

        int pieceToMove, pieceToMoveIndex;
        char startFile, endFile;
        int startRank, endRank;

        while (true) { // will keep prompting for move until valid move provided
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
        int previousMove[] = { -1 };

//        if (validMove(board, pieceToMove, endPos)) {
//            FixedArray possibleMoves =
//            getMoves(
//                board,
//                pieceToMove,
//                pieceToMoveIndex,
//                previousMove[0]
//            );
//
//
//        }

        printf("piece to move is %c\n", getPieceChar(pieceToMove));
        printf("going from: %c%d\n", startFile, startRank);
        printf("to: %c%d\n", endFile, endRank);
        printf("start position is: %d\n", pieceToMoveIndex);
        isCheckmated = true; // temp to prevent infinite loop
    }


}