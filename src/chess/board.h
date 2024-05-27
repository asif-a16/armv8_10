/*
Notes:
x represents an empty square
Capital letters are used for white pieces
N is used for knights and K for kings (just like in normal chess notation)
*/

#ifndef BOARD_H
#define BOARD_H

typedef enum {
    x = 16,
    P = 0,
    Q = 1,
    N = 2,
    RA = 3,
    RH = 4,
    B = 5,
    K = 6,
    p = 8,
    q = 9,
    n = 10,
    r = 11,
    b = 12,
    k = 13,
    ra = 14,
    rh = 15
} piece_t;;

char getPieceChar(piece_t piece){
    switch(piece){
        case P:  return 'P';
        case Q:  return 'Q';
        case N:  return 'N';
        case RA: return 'R';
        case RH: return 'R';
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

#endif