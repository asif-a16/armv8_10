#include "bishop_moves.h"
#include <stdbool.h>
#include "move_validation.h"

FixedArray bmove(piece_t *board, int startpos, int turn) {
    FixedArray validmoves;
    initFixedArray(&validmoves);
    dir_t dir = 1;
    for (int i = 0; i < 64; i ++){
        if (i % 8 == startpos % 8) {if (i > startpos) {dir = N;} else {dir = S;}}
        if (i / 8 == startpos / 8) {if (i > startpos) {dir = E;} else {dir = W;}}
        if (i % 8 < startpos % 8)  {if (i > startpos) {dir = NW;} else {dir = NE;}}
        if (i % 8 > startpos % 8)  {if (i > startpos) {dir = NE;} else {dir = SE;}}
        if(directionalValidation(board,startpos,i,dir,turn) && !(abs(dir) == 8 || abs(dir) == 1)) { addElement(&validmoves,i); }
    }
    return validmoves;
}