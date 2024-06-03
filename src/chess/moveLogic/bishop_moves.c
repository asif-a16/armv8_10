#include "bishop_moves.h"
#include "move_validation.h"
#include <stdlib.h>

FixedArray bMoves(const piece_t *board, int pos) {
    FixedArray validMoves;
    initFixedArray(&validMoves);
    directionalValidation(board, pos, NorthEast, &validMoves);
    directionalValidation(board, pos, SouthEast, &validMoves);
    directionalValidation(board, pos, SouthWest, &validMoves);
    directionalValidation(board, pos, NorthWest, &validMoves);
    return validMoves;
}

FixedArraySmall bEndpoints(const piece_t *board, int pos) {
    FixedArraySmall endpoints;
    initFixedArraySmall(&endpoints);
    directionalEndpoint(board,pos,NorthEast,&endpoints);
    directionalEndpoint(board,pos,SouthEast,&endpoints);
    directionalEndpoint(board,pos,SouthWest,&endpoints);
    directionalEndpoint(board,pos,NorthWest,&endpoints);
    return endpoints;
}