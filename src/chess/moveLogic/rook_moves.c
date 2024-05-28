#include "rook_moves.h"
#include <stdlib.h>

FixedArray rmove(piece_t *board, int startpos, int turn) {
    FixedArray validmoves;
    initFixedArray(&validmoves);
    dir_t dir = 1;
    for (int i = 0; i < 64; i ++){
        if (i >= 0 && i < 7) {dir = North;} else if (i >= 7 && i < 14) {dir = East;} else if (i >= 14 && i < 21) {dir = South;} else {dir = West;}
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
        if(directionalValidation(board,startpos,i,dir,turn) && !(abs(dir) == 9 || abs(dir) == 7)) { addElement(&validmoves,i); }
    }
    return validmoves;
}