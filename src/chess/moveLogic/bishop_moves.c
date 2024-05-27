#include "../arrays.h"
#include "../board.h"
#include <stdbool.h>

FixedArray bmove(piece_t *board, piece_t bishop, int pos){
    FixedArray validmoves;
    initFixedArray(&validmoves);

    int NEPossibleMoves[] = {pos+9,pos+18,pos+27,pos+36,pos+45,pos+54,pos+63};
    int SEPossibleMoves[] = {pos-7,pos-14,pos-21,pos-28,pos-35,pos-42,pos-49};
    int SWPossibleMoves[] = {pos-9,pos-18,pos-27,pos-36,pos-45,pos-54,pos-63};
    int NWPossibleMoves[] = {pos+7,pos+14,pos+21,pos+28,pos+35,pos+42,pos+49};
    int isBlocked = false;
    int i = 0;
    int temp = 0;
    while (!isBlocked && i < 7){
        temp = validMove(board,bishop,NEPossibleMoves[i]);
        switch (temp) {
            case 0: isBlocked = true;
            case 1: addElement(&validmoves,NEPossibleMoves[i]);
            case 2: addElement(&validmoves,NEPossibleMoves[i]); isBlocked = true;
        }
    }
    while (!isBlocked && i < 7){
        temp = validMove(board,bishop,SEPossibleMoves[i]);
        switch (temp) {
            case 0: isBlocked = true;
            case 1: addElement(&validmoves,SEPossibleMoves[i]);
            case 2: addElement(&validmoves,SEPossibleMoves[i]); isBlocked = true;
        }
    }
    while (!isBlocked && i < 7){
        temp = validMove(board,bishop,SWPossibleMoves[i]);
        switch (temp) {
            case 0: isBlocked = true;
            case 1: addElement(&validmoves,SWPossibleMoves[i]);
            case 2: addElement(&validmoves,SWPossibleMoves[i]); isBlocked = true;
        }
    }
    while (!isBlocked && i < 7){
        temp = validMove(board,bishop,NWPossibleMoves[i]);
        switch (temp) {
            case 0: isBlocked = true;
            case 1: addElement(&validmoves,NWPossibleMoves[i]);
            case 2: addElement(&validmoves,NWPossibleMoves[i]); isBlocked = true;
        }
    }
    return validmoves;
}