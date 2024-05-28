#include "rook_moves.h"
#include <stdbool.h>
#include "move_validation.h"

FixedArray rmove(piece_t *board, piece_t rook, int pos) {
    FixedArray validmoves;
    initFixedArray(&validmoves);
    int NPossibleMoves[] = {pos+8,pos+16,pos+24,pos+32,pos+40,pos+48,pos+56};
    int EPossibleMoves[] = {pos+1,pos+2, pos+3, pos+4, pos+5, pos+6, pos+7};
    int SPossibleMoves[] = {pos-8,pos-16,pos-24,pos-32,pos-40,pos-48,pos-56};
    int WPossibleMoves[] = {pos-1,pos-2, pos-3, pos-4, pos-5, pos-6, pos-7};
    bool isBlocked = false;
    int i = 0;
    int temp = 0;
    while (!isBlocked && i < 7){
        temp = validMove(board,rook,NPossibleMoves[i]);
        switch (temp) {
            case 0: isBlocked = true;
            case 1: addElement(&validmoves,NPossibleMoves[i]);
            case 2: addElement(&validmoves,NPossibleMoves[i]); isBlocked = true;
        }
    }
    while (!isBlocked && i < 7){
        temp = validMove(board,rook,EPossibleMoves[i]);
        switch (temp) {
            case 0: isBlocked = true;
            case 1: addElement(&validmoves,EPossibleMoves[i]);
            case 2: addElement(&validmoves,EPossibleMoves[i]); isBlocked = true;
        }
    }
    while (!isBlocked && i < 7){
        temp = validMove(board,rook,SPossibleMoves[i]);
        switch (temp) {
            case 0: isBlocked = true;
            case 1: addElement(&validmoves,SPossibleMoves[i]);
            case 2: addElement(&validmoves,SPossibleMoves[i]); isBlocked = true;
        }
    }
    while (!isBlocked && i < 7){
        temp = validMove(board,rook,WPossibleMoves[i]);
        switch (temp) {
            case 0: isBlocked = true;
            case 1: addElement(&validmoves,WPossibleMoves[i]);
            case 2: addElement(&validmoves,WPossibleMoves[i]); isBlocked = true;
        }
    }
    return validmoves;
}