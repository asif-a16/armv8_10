#include "check.h"
#include "get_moves.h"
#include <stdbool.h>

bool isInCheck(GameState state) {
    int currentPlayer = state.currentPlayer;
    int enemyPlayer = !(state.currentPlayer);
    piece_t * board = state.board;

    // printf("bruh=====================================\n");
    // printBoard(board);
    // printf("bruh=====================================\n");
    FixedArrayMassive enemyMoves = allPossibleMoves(board, enemyPlayer, state.previousMove);
    int kingPos = -1;
    for (int i = 0; i < 64; i++){
        if((!currentPlayer) && board[i] == K) {
            kingPos = i;
        }
        if(currentPlayer && board[i] == k) {
            kingPos = i;
        }
    }
    // printArrayMassive(enemyMoves);
    return isInMassiveArray(&enemyMoves, kingPos);
}

bool hasLegalMoves(GameState state) {
    int currentPlayer = state.currentPlayer;
    piece_t *board = state.board;
    piece_t currentPiece = x;
    Move tempMove;
    for (int i = 0; i < 64; i++){
        if (board[i] == x) { continue; }
        if(currentPlayer == BLACK) {
            if (board[i]&0b1000) {
                currentPiece = board[i];
            }
        } else if (currentPlayer == WHITE){
            if (!(board[i]&0b1000)) {
                currentPiece = board[i];
            }
        }
        FixedArray currentPiecePossibleMoves = getPossibleMoves(state.board, currentPiece, i, state.previousMove);
        if (currentPiece == K) {
            if (whiteCanCastleShort(state)) {
                addElement(&currentPiecePossibleMoves, 6);
            }
            if (whiteCanCastleLong(state)) {
                addElement(&currentPiecePossibleMoves, 2);
            }
        } else if (currentPiece == k) {
            if (blackCanCastleShort(state)) {
                addElement(&currentPiecePossibleMoves, 62);
            }
            if (blackCanCastleLong(state)) {
                addElement(&currentPiecePossibleMoves, 58);
            }
        }
        GameState tempState;
        piece_t tempBoard[64];
        for (int j = 0; j < currentPiecePossibleMoves.size; j++){
            copyBoard(tempBoard,state.board);
            tempState.board = tempBoard;
            tempState.currentPlayer = state.currentPlayer;
            tempState.wARookHasMoved = state.wARookHasMoved;
            tempState.wHRookHasMoved = state.wHRookHasMoved;
            tempState.wKingHasMoved = state.wKingHasMoved;
            tempState.bARookHasMoved = state.bARookHasMoved;
            tempState.bHRookHasMoved = state.bHRookHasMoved;
            tempState.bKingHasMoved = state.bKingHasMoved;
            tempState.endReason = state.endReason;
            tempState.previousMove = state.previousMove;
            tempMove.strtPos = i;
            tempMove.pieceToMove = currentPiece;
            tempMove.startFile = 'a' + (i % 8);
            tempMove.startRank = (i / 8) + 1;
            tempMove.endFile = 'a' + (currentPiecePossibleMoves.array[j] % 8);
            tempMove.endRank = (currentPiecePossibleMoves.array[j] / 8) + 1;
            tempMove.endPos = currentPiecePossibleMoves.array[j];
            executeMove(&tempState,tempMove);
            switchPlayer(&tempState.currentPlayer);
            if (!isInCheck(tempState)) {
                return true;
            }
        }
    }
    return false;
}

bool mate(GameState *state) {
    if(hasLegalMoves(*state)){
        return false;
    } else {
        if (isInCheck(*state)) {
            state->endReason++;
        }
        state->endReason++;
        return true;
    }
}