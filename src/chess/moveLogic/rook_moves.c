#include "rook_moves.h"
#include <stdlib.h>

FixedArray allPossibleRookMoves(const piece_t *board, int startPosition, int turn) {
    FixedArray validMoves;
    initFixedArray(&validMoves);
    dir_t dir;
    for (int i = 0; i < 64; i ++){
        if (i % 8 == startPosition % 8) {
            if (i > startPosition) { dir = North;} else { dir = South;}
        } else if (i / 8 == startPosition / 8) {
            if (i > startPosition) { dir = East;} else { dir = West;}
        } else {
            continue;
        }
        if(directionalValidation(board, startPosition, i, dir, turn)) {
            addElement(&validMoves, i);
        }
    }
    return validMoves;
}