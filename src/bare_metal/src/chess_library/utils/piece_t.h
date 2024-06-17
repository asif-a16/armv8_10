#ifndef ARMV8_10_PIECE_T_H
#define ARMV8_10_PIECE_T_H

typedef enum {
    P = 0,
    Q = 1,
    N = 2,
    R = 3,
    B = 4,
    K = 5,
    p = 8,
    q,
    n,
    r,
    b,
    k,
    x = 16
} piece_t;

char getPieceChar(piece_t piece);

#endif //ARMV8_10_PIECE_T_H
