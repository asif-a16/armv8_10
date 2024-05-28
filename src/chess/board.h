/*
Notes:
x represents an empty square
Capital letters are used for white pieces
N is used for knights and K for kings (just like in normal chess notation)
*/

#ifndef BOARD_H
#define BOARD_H

#include <stdio.h>

#define startPos {          \
     3, 2, 4, 1, 5, 4, 2, 3,\
     0, 0, 0, 0, 0, 0, 0, 0,\
    16,16,16,16,16,16,16,16,\
    16,16,16,16,16,16,16,16,\
    16,16,16,16,16,16,16,16,\
    16,16,16,16,16,16,16,16,\
     8, 8, 8, 8, 8, 8, 8, 8,\
    11,10,12, 9,13,12,10,11 \
}

typedef enum {
    x = 16,
    P = 0,
    Q = 1,
    N = 2,
    R = 3,
    B = 4,
    K = 5,
    p = 8,
    q = 9,
    n = 10,
    r = 11,
    b = 12,
    k = 13
} piece_t;

char getPieceChar(piece_t piece){
    switch(piece){
        case P:  return 'P';
        case Q:  return 'Q';
        case N:  return 'N';
        case R:  return 'R';
        case B:  return 'B';
        case K:  return 'K';
        case p:  return 'p';
        case q:  return 'q';
        case n:  return 'n';
        case r:  return 'r';
        case b:  return 'b';
        case k:  return 'k';
        default: return '-';
    }
}

void printBoard(piece_t *board);

#endif