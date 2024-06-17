#include "rook_moves.h"
#include <stdlib.h>

FixedArray rMoves(const piece_t *board, int pos) {
    FixedArray validMoves;
    initFixedArray(&validMoves);
    directionalValidation(board, pos, North, &validMoves);
    directionalValidation(board, pos, East, &validMoves);
    directionalValidation(board, pos, South, &validMoves);
    directionalValidation(board, pos, West, &validMoves);
    return validMoves;
}

FixedArraySmall rEndpoints(const piece_t *board, int pos) {
    FixedArraySmall endpoints;
    initFixedArraySmall(&endpoints);
    directionalEndpoint(board,pos,North,&endpoints);
    directionalEndpoint(board,pos,East,&endpoints);
    directionalEndpoint(board,pos,South,&endpoints);
    directionalEndpoint(board,pos,West,&endpoints);
    return endpoints;
}