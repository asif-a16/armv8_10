#ifndef ARMV8_10_KING_MOVES_H
#define ARMV8_10_KING_MOVES_H

#include "../arrays.h"
#include "../board.h"

FixedArray allPossibleKingMoves(piece_t *board, piece_t king, int pos);
bool wSCastle(piece_t *board, int kingMoved, int hRookMoved);
bool wLCastle(piece_t *board, int kingMoved, int aRookMoved);
bool bSCastle(piece_t *board, int kingMoved, int hRookMoved);
bool bLCastle(piece_t *board, int kingMoved, int aRookMoved);

#endif //ARMV8_10_KING_MOVES_H
