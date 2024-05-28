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
        if (i % 8 == startpos % 8) {if (i > startpos) {dir = North;} else {dir = South;}}
        if (i / 8 == startpos / 8) {if (i > startpos) {dir = East;} else {dir = West;}}
        if (i % 8 < startpos % 8)  {if (i > startpos) {dir = NorthWest;} else {dir = SouthWest;}}
        if (i % 8 > startpos % 8)  {if (i > startpos) {dir = NorthEast;} else {dir = SouthEast;}}
        if(directionalValidation(board,startpos,i,dir,turn) && !(abs(dir) == 9 || abs(dir) == 7)) { addElement(&validmoves,i); }
    }
    return validmoves;
    return validmoves;
}