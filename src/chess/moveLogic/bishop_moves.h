#ifndef ARMV8_10_BISHOP_MOVES_H
#define ARMV8_10_BISHOP_MOVES_H
#include "move_validation.h"
#include "../board.h"
#include "../arrays.h"

FixedArray bmove(piece_t *board, piece_t bishop, int pos);

#endif //ARMV8_10_BISHOP_MOVES_H
