#include "get_moves.h"
#include "bishop_moves.h"
#include "pawn_moves.h"
#include "rook_moves.h"
#include "queen_moves.h"
#include "knight_moves.h"
#include "king_moves.h"
#include <stdlib.h>


FixedArray getPossibleMoves(piece_t *board, int pos, int prevMove) {
    FixedArray emptyArray = { .size = 0 };

    switch (board[pos]) {
        case P:
        case p:
            return pMoves(board,pos,prevMove);

        case Q:
        case q:
            return qMoves(board, pos);

        case N:
        case n:
            return nMoves(board, pos);

        case R:
        case r:
            return rMoves(board, pos);

        case B:
        case b:
            return bMoves(board, pos);

        case K:
        case k:
            return kMoves(board, pos);

        default:
            return emptyArray;
    }
}

FixedArraySmall getEndpoints(piece_t *board, int pos, int prevMove){
    FixedArraySmall emptyArray = { .size = 0 };

    switch (board[pos]) {
        case P:
        case p:
            return pEndpoints(board,pos,prevMove);

        case Q:
        case q:
            return qEndpoints(board, pos);

        case N:
        case n:
            return nEndpoints(board, pos);

        case R:
        case r:
            return rEndpoints(board, pos);

        case B:
        case b:
            return bEndpoints(board, pos);

        case K:
        case k:
            return kEndpoints(board, pos);

        default:
            return emptyArray;
    }
}

FixedArrayLarge allEndpoints(piece_t *board, int currentPlayer, int prev) {
    FixedArrayLarge endpoints;
    initFixedArrayLarge(&endpoints);

    for (int i = 0; i < FULL_BOARD_SIZE; i++) {
        int currentPiece = board[i];
        if (currentPiece & 0b10000) {
            continue;
        }
        if ((currentPlayer && (currentPiece&0b1000)) || (!currentPlayer && !(currentPiece&0b1000))) {
            FixedArraySmall possiblePieceMoves = getEndpoints(board, i, prev);
            mergeEndpoints(&endpoints,&possiblePieceMoves);
        }
    }
    return endpoints;
}

int check_in_range(int pos) {
    return (pos > 63 || pos < 0);
}

int calculatePos(int rank, char file) {
    return (rank - 1) * 8 + file - 'a';
}

void copyBoard(piece_t dest[64], const piece_t src[64]){
    for(int i = 0; i < 64; i++){
        dest[i] = src[i];
    }
}
