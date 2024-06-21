#include "queen_moves.h"

void qMoves(FixedArray *validMoves, piece_t *board, int pos) {
    bMoves(validMoves, board, pos);
    FixedArray straightMoves;
    rMoves(&straightMoves, board, pos);
    mergeArrays(validMoves, &straightMoves);
}

void qEndpoints(FixedArraySmall *endpoints, piece_t *board, int pos){
    bEndpoints(endpoints, board, pos);
    FixedArraySmall straightEndpoints;
    rEndpoints(&straightEndpoints, board, pos);
    mergeSmall(endpoints, &straightEndpoints);
}