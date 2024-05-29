#include "get_moves.h"
#include "bishop_moves.h"
#include "pawn_moves.h"
#include "rook_moves.h"
#include "queen_moves.h"
#include "knight_moves.h"
#include "king_moves.h"

FixedArray getMoves(GameState state, Move move) {
    FixedArray emptyArray = { .size = 0 };
    int currentPlayer = state.currentPlayer;
    piece_t * board = state.board;
    int pos = move.strtPos;
    int prevMove = state.previousMove;
    int piece = move.pieceToMove;

    switch (piece) {
    case P:
        return allPossibleWhitePawnMoves(board, pos, prevMove);

    case p:
        return allPossibleBlackPawnMoves(board, pos, prevMove);

    case Q:
    case q:
        return allPossibleQueenMoves(board, pos, currentPlayer);

    case N:
    case n:
        return allPossibleKnightMoves(board, piece, pos);

    case R:
    case r:
        return allPossibleRookMoves(board, pos, currentPlayer);

    case B:
    case b:
        return allPossibleBishopMoves(board, pos, currentPlayer);

    case K:
    case k:
        return allPossibleKingMoves(state, move);

    default:
        return emptyArray;
    }
}

FixedArrayLarge allPossibleMoves(GameState state, Move move) {
    FixedArrayLarge allMovesPossible;
    initFixedArrayLarge(&allMovesPossible);
    int currentPlayer = state.currentPlayer;
    piece_t * board = state.board;

    for (int i = 0; i < FULL_BOARD_SIZE; i++) {
        int currentPiece = board[i];
        bool isEmpty = currentPiece & 0b10000;
        if (isEmpty) {
            continue;
        }
        
        bool isBlack = (currentPiece & 0b1000) != 0;
        bool isSameColour = isBlack == currentPlayer;
        
        if (isSameColour) {
            FixedArray movesPossibleForCurrentPiece =
             getMoves(state, move);

            arrayUnion(&allMovesPossible, &movesPossibleForCurrentPiece);
        }
        
    }
    return allMovesPossible;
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

        if (!isFileInBoard(startFile) || !isFileInBoard(endFile) ||
            !isRankInBoard(startRank) || !isRankInBoard(endRank)) {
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