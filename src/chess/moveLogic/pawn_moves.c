#include "pawn_moves.h"
#include <stdbool.h>
#include "move_validation.h"

void addPossibleEnPassant(int pos, int prev, FixedArray *possibleMoves, piece_t piece){
    if (piece&0b1000) {
        int possibleEPs[] = {pos - 7, pos - 9};

        for (int i = 0; i < 2; i++) {
            if (possibleEPs[i] >= 16 && possibleEPs[i] < 24 && possibleEPs[i] + 8 == prev) {
                addElement(possibleMoves, possibleEPs[i]);
            }
        }
    } else {
        int possibleEPs[] = {pos + 7, pos + 9};

        for (int i = 0; i < 2; i++) {
            if (possibleEPs[i] >= 40 && possibleEPs[i] < 48 && possibleEPs[i] - 8 == prev) {
                addElement(possibleMoves, possibleEPs[i]);
            }
        }
    }
}

FixedArray allPossiblePawnMoves(const piece_t *board, int pos, int prev) { //Return a list of possible moves for that singular pawn
    FixedArray validMoves;
    initFixedArray(&validMoves);

    FixedArrayTiny possiblePushes;
    initFixedArrayTiny(&possiblePushes);

    FixedArrayTiny possibleCaptures;
    initFixedArrayTiny(&possibleCaptures);
    if (board[pos]&0b1000) { //Checks if the pawn is black
        addElementT(&possiblePushes, pos - 8);
        switch (pos % 8){
            case 0: addElementT(&possibleCaptures,pos-7); break;
            case 7: addElementT(&possibleCaptures,pos-9); break;
            default: addElementT(&possibleCaptures,pos-7); addElementT(&possibleCaptures,pos-9);
        }
        if (pos >= 48 && pos < 56) { //Checks if the pawn has been moved out of the seventh rank
            addElementT(&possiblePushes, pos - 16);
        }
        for (int i = 0; i < possibleCaptures.size; i++){
            if(pawnCanCapture(board, 8, possibleCaptures.array[i])) {
                addElement(&validMoves, possibleCaptures.array[i]);
            }
        }
    } else {
        addElementT(&possiblePushes, pos + 8);
        switch (pos % 8){
            case 0: addElementT(&possibleCaptures,pos+9); break;
            case 7: addElementT(&possibleCaptures,pos+7); break;
            default: addElementT(&possibleCaptures,pos+7); addElementT(&possibleCaptures,pos+9);
        }
        if (pos >= 8 && pos < 16) { //Checks if the pawn has been moved out of the second rank
            addElementT(&possiblePushes, pos + 16);
        }
        for (int i = 0; i < possibleCaptures.size; i++){
            if(pawnCanCapture(board, 0, possibleCaptures.array[i])) {
                addElement(&validMoves, possibleCaptures.array[i]);
            }
        }
    }

    bool isBlocked = false;
    int squareAheadOfPawn = 0;
    while (squareAheadOfPawn < possiblePushes.size && !isBlocked){
        if(isPawnNotBlocked(board, possiblePushes.array[squareAheadOfPawn])) {
            addElement(&validMoves, possiblePushes.array[squareAheadOfPawn]);
            squareAheadOfPawn++;
        } else {
            isBlocked = true;
        }
    }

    addPossibleEnPassant(pos,prev,&validMoves,board[pos]);
    return validMoves;
}
