#include "king_moves.h"
#include "move_validation.h"
#include <stdbool.h>

bool whiteCanCastleShort(GameState *state) {
    piece_t * board = state->board;
    FixedArrayLarge enemyMoves = allEndpoints(board, BLACK_PLAYER, state->previousMove);
    if (!isInLargeArray(&enemyMoves,4) && !isInLargeArray(&enemyMoves,5) && !isInLargeArray(&enemyMoves,6) && !state->wKingHasMoved && !state->wHRookHasMoved && board[7] == R) {
        return (board[5] == x && board[6] == x);
    } else return false;
}

bool whiteCanCastleLong(GameState *state) {
    piece_t * board = state->board;
    FixedArrayLarge enemyMoves = allEndpoints(board, BLACK_PLAYER, state->previousMove);
    if (!isInLargeArray(&enemyMoves,2) && !isInLargeArray(&enemyMoves,3) && !isInLargeArray(&enemyMoves,4) && !state->wKingHasMoved && !state->wARookHasMoved && board[0] == R) {
        return (board[1] == x && board[2] == x && board[3] == x);
    } else return false;
}

bool blackCanCastleShort(GameState *state) {
    piece_t * board = state->board;
    FixedArrayLarge enemyMoves = allEndpoints(board, WHITE_PLAYER, state->previousMove);
    if (!isInLargeArray(&enemyMoves,60) && !isInLargeArray(&enemyMoves,61) && !isInLargeArray(&enemyMoves,62) && !state->bKingHasMoved && !state->bHRookHasMoved && board[63] == r) {
        return (board[61] == x && board[62] == x);
    } else return false;
}

bool blackCanCastleLong(GameState *state) {
    piece_t * board = state->board;
    FixedArrayLarge enemyMoves = allEndpoints(board, WHITE_PLAYER, state->previousMove);
    if (!isInLargeArray(&enemyMoves,58) && !isInLargeArray(&enemyMoves,59) && !isInLargeArray(&enemyMoves,60) && !state->bKingHasMoved && !state->bARookHasMoved && board[56] == r) {
        return (board[57] == x && board[58] == x && board[59] == x);
    } else return false;
}

FixedArraySmall kEndpoints(piece_t *board, int pos) {
    FixedArraySmall validMoves;
    initFixedArraySmall(&validMoves);

    int possibleMoves[] = {pos + 8, pos + 9, pos + 1, pos - 7, pos - 8, pos - 9, pos - 1, pos + 7};

    for (int i = 0; i < sizeof(possibleMoves) / sizeof(int); i++){
        if(validateMove(board, pos, possibleMoves[i]) && possibleMoves[i] >= 0 && possibleMoves[i] < 64) {
            addElementSmall(&validMoves, possibleMoves[i]);
        }
    }
    return validMoves;
}

FixedArray kMoves(piece_t *board, int pos){
    FixedArray validMoves;
    initFixedArray(&validMoves);
    FixedArraySmall endpoints = kEndpoints(board,pos);
    cast(&validMoves,&endpoints);
    return validMoves;
}



//    if (whiteCanCastleShort(state, move)) {
//        addElement(&validMoves, 6);
//    }
//    if (whiteCanCastleLong(state, move)) {
//        addElement(&validMoves, 2);
//    }