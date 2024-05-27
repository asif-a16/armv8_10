#include "../arrays.h"
#include "../board.h"
#include "rook_moves.c"

FixedArray qmove(piece_t *board, piece_t queen, int pos) {

    FixedArray bishopMoves = bmove(board,queen,pos);
    FixedArray rookMoves = rmove(board,queen,pos);

    return mergeArrays(
        &bishopMoves,
        &rookMoves
    );
}