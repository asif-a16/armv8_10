/*
Notes:
x represents an empty square
Capital letters are used for white pieces
N is used for knights and K for kings (just like in normal chess notation)
*/

#ifndef BOARD_H
#define BOARD_H

#include <stdio.h>
#include "piece_t.h"

//#define newBoard {          \
//     3, 2, 4, 1, 5, 4, 2, 3,\
//     0, 0, 0, 0, 0, 0, 0, 0,\
//    16,16,16,16,16,16,16,16,\
//    16,16,16,16,16,16,16,16,\
//    16,16,16,16,16,16,16,16,\
//    16,16,16,16,16,16,16,16,\
//     8, 8, 8, 8, 8, 8, 8, 8,\
//    11,10,12, 9,13,12,10,11 \
//}

#define newBoard {          \
     3, 2, 4, 1, 5, 4, 2, 3,\
     0, 0, 0, 0, 0, 0, 0, 0,\
    16,16,16,2,16,16,16,16,\
    16,16,16,16,8,16,16,16,\
    16,16,16,16,16,16,16,16,\
    16,16,16,16,16,16,16,16,\
     8, 8, 8, 8, 8, 8, 8, 8,\
    11,10,12, 9,13,12,10,11 \
}

void printBoard(piece_t *board);

#endif