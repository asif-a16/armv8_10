#include "get_moves.h"
#include "bishop_moves.h"
#include "pawn_moves.h"
#include "rook_moves.h"
#include "queen_moves.h"
#include "knight_moves.h"
#include "king_moves.h"
#include <string.h>

FixedArray getMoves(piece_t *board, piece_t piece, int pos, int prevMove) {
    FixedArray fa = { .size = 0 };
    switch (piece) {
    case P:
        return possibleWhitePawnMoves(board, piece, pos, prevMove);

    case p:
        return possibleBlackPawnMoves(board, piece, pos, prevMove);

    case Q:
    case q:
        return qmove(board, pos, piece&0b1000);

    case N:
    case n:
        return nmove(board, piece, pos);

    case R:
    case r:
        return rmove(board, pos, piece&0b1000);

    case B:
    case b:
        return bmove(board, pos, piece&0b1000);

    case K:
    case k:
        return kmove(board, pos, piece&0b1000);

    default:
        return fa;
    }
}

FixedArrayLarge allPossibleMoves(piece_t *board, const int *currentPlayer, int prev) {
    FixedArrayLarge allMovesPossible;
    initFixedArrayLarge(&allMovesPossible);

    for (int i = 0; i < FULL_BOARD_SIZE; i++) {
        int currentPiece = board[i];
        bool isEmpty = currentPiece & 0b10000;
        if (isEmpty) {
            continue;
        }
        
        bool isBlack = (currentPiece & 0b1000) != 0;
        bool isSameColour = isBlack == *currentPlayer;
        
        if (isSameColour) {
            FixedArray movesPossibleForCurrentPiece =
             getMoves(board, currentPiece, i, prev);

            arrayUnion(&allMovesPossible, &movesPossibleForCurrentPiece);
        }
        
    }
    return allMovesPossible;
}

void copyFixedArray(FixedArray *dest, FixedArray *src) {
    if (src->size <= MAX_SIZE) {
        memcpy(dest->array, src->array, src->size * sizeof(int));
        dest->size = src->size;
    }
}

FixedArrayMassive allMovesMassive(piece_t *board, int *currentPlayer, int prev) {
    FixedArrayMassive allMoves = { .size = 0 };

    for (int i = 0; i < FULL_BOARD_SIZE; i++) {
        int currentPiece = board[i];
        bool isEmpty = currentPiece & 0b10000;
        if (isEmpty) {
            continue;
        }
        
        bool isBlack = (currentPiece & 0b1000) != 0;
        bool isSameColour = isBlack == *currentPlayer;
        
        if (isSameColour) {
            FixedArray movesPossibleForCurrentPiece =
             getMoves(board, currentPiece, i, prev);

             copyFixedArray(&allMoves.array[i], &movesPossibleForCurrentPiece);
        }
        
    }
    return allMoves;
}

char* getPlayerMove() {
    static char move[6];
    printf("Enter your move: ");
    scanf("%5s", move);

    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
    return move;
}

bool isFileInBoard(char file) {
    return file >= 'a' && file <= 'h';
}

bool isRankInBoard(int rank) {
    return rank >= 1 && rank <= 8;
}

int calculatePos(int rank, char file) {
    return (rank - 1) * 8 + file - 'a';
}

Move getValidMove(GameState *state) {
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

        if (!(isFileInBoard(startFile) && isFileInBoard(endFile)
              && isRankInBoard(startRank) && isRankInBoard(endRank))) {
            printf("bruh please give valid range\n\n");
            continue;
        }


        moveResult.strtPos = calculatePos(startRank, startFile);
        moveResult.endPos = calculatePos(endRank, endFile);

        pieceToMove = state->board[moveResult.strtPos];

        if (pieceToMove & 0b10000) { // piece to move is empty
            printf("bro theres nothing there to move\n\n");
            continue;
        }

        bool isBlack = (pieceToMove & 0b1000) != 0;
        bool isSameColour = isBlack == state->currentPlayer;

        if (isSameColour) {
            moveResult.pieceToMove = pieceToMove;
            moveResult.startFile = startFile;
            moveResult.endFile = endFile;
            moveResult.startRank = startRank;
            moveResult.endRank = endRank;
            return moveResult;
        }
        printf("Must select your own piece\n\n");
    }
}