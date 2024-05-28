#ifndef ARMV8_10_PIECE_T_H
#define ARMV8_10_PIECE_T_H

typedef enum {
    P,
    Q,
    N,
    R,
    B,
    K,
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
