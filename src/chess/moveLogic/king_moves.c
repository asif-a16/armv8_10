#include "king_moves.h"
#include "move_validation.h"
#include <stdbool.h>



//All castle functions return true/false, unlike everything else that returns all possible moves

bool whiteCanCastleShort(GameState state, Move move) {
    piece_t * board = state.board;
    FixedArrayLarge enemyMoves;
    enemyMoves = allPossibleMoves(state, move);
    if (!(isInLargeArray(&enemyMoves,4) || isInLargeArray(&enemyMoves,5) || isInLargeArray(&enemyMoves,6) || state.wKingHasMoved || state.wHRookHasMoved)) {
        return (board[5] == 16 && board[6] == 16);
    } else return false;
}

bool whiteCanCastleLong(GameState state, Move move) {
    piece_t * board = state.board;
    FixedArrayLarge enemyMoves;
    enemyMoves = allPossibleMoves(state, move);
    if (!(isInLargeArray(&enemyMoves,4) || isInLargeArray(&enemyMoves,5) || isInLargeArray(&enemyMoves,6) || state.wKingHasMoved || state.wARookHasMoved)) {
        return (board[1] == 16 && board[2] == 16 && board[3] == 16);
    } else return false;
}
//
//
//bool bSCastle(piece_t *board, int kingMoved, int hRookMoved) {
//      int enemyMoves[] = allPossibleMoves(board,0);
//      if (!(isInArray(enemyMoves,60) || isInArray(enemyMoves,61) || isInArray(enemyMoves,62) || kingMoved || hRookMoved)){
//          return (board[61] == 16 && board[62] == 16);
//      } else { return false; }
//}
//
//bool bLCastle(piece_t *board, int kingMoved, int aRookMoved) {
//      int enemyMoves[] = allPossibleMoves(board,0);
//      if (!(isInArray(enemyMoves,58) || isInArray(enemyMoves,59) || isInArray(enemyMoves,60) || kingMoved || hRookMoved)){
//          return (board[57] == 16 && board[58] == 16 && board[59] == 16);
//      } else { return false; }
//}

FixedArray allPossibleKingMoves(GameState state, Move move) {
    int pos = move.strtPos;
    piece_t * board = state.board;
    FixedArray validMoves;
    initFixedArray(&validMoves);

    int possibleMoves[] = {pos + 8, pos + 9, pos + 1, pos - 7, pos - 8, pos - 9, pos - 1, pos + 7};

    for (int i = 0; i < 8; i++) {
        if(validateMove(board, move.pieceToMove, possibleMoves[i])) {
            addElement(&validMoves, possibleMoves[i]);
        }
    }
//    allPossibleMoves(state, move); segmentation fault


//    if (whiteCanCastleShort(state, move)) {
//        addElement(&validMoves, 6);
//    }
//    if (whiteCanCastleLong(state, move)) {
//        addElement(&validMoves, 2);
//    }
    return validMoves;
}