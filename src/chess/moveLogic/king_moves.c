#include "king_moves.h"
#include "move_validation.h"
#include <stdbool.h>



//All castle functions return true/false, unlike everything else that returns all possible moves

bool whiteCanCastleShort(GameState state) {
    piece_t * board = state.board;
    FixedArrayMassive enemyMoves;
    enemyMoves = allPossibleMoves(board, &state.currentPlayer, state.previousMove);
    if (!isInMassiveArray(&enemyMoves,4) && !isInMassiveArray(&enemyMoves,5) && !isInMassiveArray(&enemyMoves,6) && !state.wKingHasMoved && !state.wHRookHasMoved && board[7] == R) {
        return (board[5] == 16 && board[6] == 16);
    } else return false;
}

bool whiteCanCastleLong(GameState state) {
    piece_t * board = state.board;
    FixedArrayMassive enemyMoves;
    enemyMoves = allPossibleMoves(board, &state.currentPlayer, state.previousMove);
    if (!isInMassiveArray(&enemyMoves,4) && !isInMassiveArray(&enemyMoves,5) && !isInMassiveArray(&enemyMoves,6) && !state.wKingHasMoved && !state.wARookHasMoved && board[0] == R) {
        return (board[1] == 16 && board[2] == 16 && board[3] == 16);
    } else return false;
}

bool blackCanCastleShort(GameState state) {
    piece_t * board = state.board;
    FixedArrayMassive enemyMoves;
    enemyMoves = allPossibleMoves(board, &state.currentPlayer, state.previousMove);
    if (!isInMassiveArray(&enemyMoves,60) && !isInMassiveArray(&enemyMoves,61) && !isInMassiveArray(&enemyMoves,62) && !state.bKingHasMoved && !state.bHRookHasMoved && board[63] == r) {
        return (board[1] == 16 && board[2] == 16 && board[3] == 16);
    } else return false;
}

bool blackCanCastleLong(GameState state) {
    piece_t * board = state.board;
    FixedArrayMassive enemyMoves;
    enemyMoves = allPossibleMoves(board, &state.currentPlayer, state.previousMove);
    if (!isInMassiveArray(&enemyMoves,58) && !isInMassiveArray(&enemyMoves,59) && !isInMassiveArray(&enemyMoves,60) && !state.bKingHasMoved && !state.bARookHasMoved && board[56] == r) {
        return (board[1] == 16 && board[2] == 16 && board[3] == 16);
    } else return false;
}

FixedArray allPossibleKingMoves(piece_t *board, piece_t king, int pos) {
    FixedArray validMoves;
    initFixedArray(&validMoves);

    int possibleMoves[] = {pos + 8, pos + 9, pos + 1, pos - 7, pos - 8, pos - 9, pos - 1, pos + 7};

    for (int i = 0; i < sizeof(possibleMoves) / sizeof(int); i++){
        if(validateMove(board, king, possibleMoves[i]) && possibleMoves[i] >= 0 && possibleMoves[i] < 64) {
            addElement(&validMoves, possibleMoves[i]);
        }
    }
    return validMoves;
}



//    if (whiteCanCastleShort(state, move)) {
//        addElement(&validMoves, 6);
//    }
//    if (whiteCanCastleLong(state, move)) {
//        addElement(&validMoves, 2);
//    }