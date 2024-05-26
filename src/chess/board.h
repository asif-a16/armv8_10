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
    R = 3,
    B = 4,
    K = 5,
    p = 8,
    q = 9,
    n = 10,
    r = 11,
    b = 12,
    k = 13
} piece_t;;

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

int getFileInt(char file){
    switch(file){
        case 'a':  return 1;
        case 'b':  return 2;
        case 'c':  return 3;
        case 'd':  return 4;
        case 'e':  return 5;
        case 'f':  return 6;
        case 'g':  return 7;
        case 'h':  return 8;
        default: return 0;
    }
}

#endif