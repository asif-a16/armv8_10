#include "queen_moves.h"
#include <stdlib.h>

FixedArray allPossibleQueenMoves(const piece_t *board, int startpos, int turn) {
    FixedArray validMoves;
    initFixedArray(&validMoves);
    dir_t dir = 1;
    for (int i = 0; i < 64; i ++){
        if (i % 8 == startpos % 8) {
            if (i > startpos) {dir = North;} else {dir = South;}
        } else if (i / 8 == startpos / 8) {
            if (i > startpos) {dir = East;} else {dir = West;}
        } else {
            if (i % 8 < startpos % 8)  {
                if (i > startpos) {dir = NorthWest;} else {dir = SouthWest;}
            } else {
                if (i > startpos) {dir = NorthEast;} else {dir = SouthEast;}
            }
        }
        if(directionalValidation(board,startpos,i,dir,turn)) { addElement(&validMoves, i); }
    }
    return validMoves;
}