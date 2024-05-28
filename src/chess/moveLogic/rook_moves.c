#include "rook_moves.h"
#include <stdlib.h>

FixedArray rmove(piece_t *board, int startpos, int turn) {
    FixedArray validmoves;
    initFixedArray(&validmoves);
    dir_t dir = 1;
    for (int i = 0; i < 64; i ++){
        if (i == startpos) {
            continue;
        } else {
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
        }
        if(directionalValidation(board,startpos,i,dir,turn) && !(abs(dir) == 7 || abs(dir) == 9)) { addElement(&validmoves,i); }
    }
    return validmoves;
}