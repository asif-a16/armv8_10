#ifndef ARMV8_10_INTERFACE_H
#define ARMV8_10_INTERFACE_H

#include "moveLogic/move_validation.h"
#include "moveLogic/get_moves.h"

#define WHITE 0
#define BLACK 1

typedef struct {
    int strtPos;
    int endPos;
    piece_t pieceToMove;
    char startFile, endFile;
    int startRank, endRank;
} Move;


#endif //ARMV8_10_INTERFACE_H
