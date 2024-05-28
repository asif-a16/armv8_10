#include "rook_moves.h"
#include <stdlib.h>

FixedArray rmove(piece_t *board, int startpos, int turn) {
    FixedArray validmoves;
    initFixedArray(&validmoves);
    dir_t dir = 1;
    for (int i = 0; i < 64; i ++){
        if (i % 8 == startpos % 8) {
            if (i > startpos) {dir = North;} else {dir = South;}
        } else if (i / 8 == startpos / 8) {
            if (i > startpos) {dir = East;} else {dir = West;}
        } else {
            continue;
        }
        if(directionalValidation(board,startpos,i,dir,turn)) { addElement(&validmoves,i); }
    }
    return validmoves;
}