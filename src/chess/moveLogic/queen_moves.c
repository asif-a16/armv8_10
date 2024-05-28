#include "queen_moves.h"
#include "bishop_moves.h"
#include "rook_moves.h"

FixedArray qmove(piece_t *board, piece_t queen, int pos) {

    FixedArray bishopMoves = bmove(board,queen,pos);
    FixedArray rookMoves = rmove(board,queen,pos);

    return mergeArrays(
        &bishopMoves,
        &rookMoves
    );
}