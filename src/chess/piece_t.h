#ifndef ARMV8_10_PIECE_T_H
#define ARMV8_10_PIECE_T_H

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

char getPieceChar(piece_t piece);

#endif //ARMV8_10_PIECE_T_H
