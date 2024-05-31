#ifndef ARMV8_10_QUEEN_MOVES_H
#define ARMV8_10_QUEEN_MOVES_H

#include "../arrays.h"
#include "../board.h"
#include "move_validation.h"
#include "rook_moves.h"
#include "bishop_moves.h"

FixedArray allPossibleQueenMoves(const piece_t *board, int startpos, int turn);

#endif //ARMV8_10_QUEEN_MOVES_H
