#include "get_moves.h"
#include "bishop_moves.h"
#include "pawn_moves.h"
#include "rook_moves.h"
#include "queen_moves.h"
#include "knight_moves.h"
#include "king_moves.h"

FixedArray getMoves(piece_t *board, piece_t piece, int pos, int prevMove) {
    switch (piece) {
    case P:
        return wpmove(board, piece, pos, prevMove);

    case p:
        return bpmove(board, piece, pos, prevMove);

    case Q:
    case q:
        return qmove(board, piece, pos);

    case N:
    case n:
        return nmove(board, piece, pos);

    case R:
    case r:
        return rmove(board, piece, pos);

    case B:
    case b:
        return bmove(board, piece, pos);

    case K:
    case k:
        return kmove(board, piece, pos);
    
    default:
        FixedArray fa = { .size = 0 };
        return fa;
    }
}

FixedArrayLarge allPossibleMoves(piece_t *board, int *currentPlayer, int prev) {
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

             copyFixedArray(&allMoves.array, &movesPossibleForCurrentPiece);
        }
        
    }
    return allMoves;
}

FixedArrayLarge allMoves(piece_t *board, int *currentPlayer, int prev) {
    FixedArrayLarge allM;
    initFixedArrayLarge(&allM);
}