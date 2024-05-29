#include "bishop_moves.h"
#include "move_validation.h"
#include <stdlib.h>

FixedArray allPossibleBishopMoves(const piece_t *board, int startpos, int turn) {
    FixedArray validMoves;
    initFixedArray(&validMoves);
    dir_t dir = 1;
    for (int i = 0; i < 64; i ++){
        if ((i % 8 == startpos % 8) && (i / 8 == startpos / 8)) {
            continue;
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