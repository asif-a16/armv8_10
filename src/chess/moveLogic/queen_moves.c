#include "queen_moves.h"

FixedArray qMoves(const piece_t *board, int pos) {
    FixedArray diagMoves = bMoves(board, pos);
    FixedArray straightMoves = rMoves(board, pos);
    mergeArrays(&diagMoves, &straightMoves);
    return diagMoves;
}

FixedArraySmall qEndpoints(const piece_t *board, int pos){
    FixedArraySmall diagMoves = bEndpoints(board, pos);
    FixedArraySmall straightMoves = rEndpoints(board, pos);
    mergeSmall(&diagMoves, &straightMoves);
    return diagMoves;
}