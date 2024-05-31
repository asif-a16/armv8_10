#include "queen_moves.h"

FixedArray allPossibleQueenMoves(const piece_t *board, int startpos, int turn) {
    FixedArray diagMoves = allPossibleBishopMoves(board, startpos, turn);
    FixedArray straightMoves = allPossibleRookMoves(board, startpos, turn);
    mergeArrays(&diagMoves, &straightMoves);
    return diagMoves;
}