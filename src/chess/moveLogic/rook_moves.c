#include "rook_moves.h"
#include <stdbool.h>
#include "move_validation.h"

FixedArray rmove(piece_t *board, int startpos, int turn) {
    FixedArray validmoves;
    initFixedArray(&validmoves);
    FixedArray validmoves;
    initFixedArray(&validmoves);
    dir_t dir = 1;
    for (int i = 0; i < 64; i ++){
        if (i % 8 == startpos % 8) {if (i > startpos) {dir = N;} else {dir = S;}}
        if (i / 8 == startpos / 8) {if (i > startpos) {dir = E;} else {dir = W;}}
        if (i % 8 < startpos % 8)  {if (i > startpos) {dir = NW;} else {dir = NE;}}
        if (i % 8 > startpos % 8)  {if (i > startpos) {dir = NE;} else {dir = SE;}}
        if(directionalValidation(board,startpos,i,dir,turn) && !(abs(dir) == 9 || abs(dir) == 7)) { addElement(&validmoves,i); }
    }
    return validmoves;
    return validmoves;
}