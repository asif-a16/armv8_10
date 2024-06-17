#include "pawn_moves.h"
#include <stdbool.h>
#include "move_validation.h"

void addEnPassant(int pos, int prev, FixedArraySmall *possibleMoves, piece_t piece){
    if (piece&0b1000) {
        int possibleEPs[] = {pos - 7, pos - 9};

        for (int i = 0; i < 2; i++) {
            if (possibleEPs[i] >= 16 && possibleEPs[i] < 24 && possibleEPs[i] + 8 == prev) {
                addElementSmall(possibleMoves, possibleEPs[i]);
            }
        }
    } else {
        int possibleEPs[] = {pos + 7, pos + 9};

        for (int i = 0; i < 2; i++) {
            if (possibleEPs[i] >= 40 && possibleEPs[i] < 48 && possibleEPs[i] - 8 == prev) {
                addElementSmall(possibleMoves, possibleEPs[i]);
            }
        }
    }
}

FixedArraySmall pEndpoints(const piece_t *board, int pos, int prev) { //Return a list of possible moves for that singular pawn
    FixedArraySmall validMoves;
    initFixedArraySmall(&validMoves);

    FixedArraySmall possiblePushes;
    initFixedArraySmall(&possiblePushes);

    FixedArraySmall possibleCaptures;
    initFixedArraySmall(&possibleCaptures);
    if (board[pos]&0b1000) { //Checks if the pawn is black
        addElementSmall(&possiblePushes, pos - 8);
        switch (pos % 8){
            case 0: addElementSmall(&possibleCaptures,pos-7); break;
            case 7: addElementSmall(&possibleCaptures,pos-9); break;
            default: addElementSmall(&possibleCaptures,pos-7); addElementSmall(&possibleCaptures,pos-9);
        }
        if (pos >= 48 && pos < 56) { //Checks if the pawn has been moved out of the seventh rank
            addElementSmall(&possiblePushes, pos - 16);
        }
        for (int i = 0; i < possibleCaptures.size; i++){
            if(pawnCanCapture(board, 8, possibleCaptures.array[i])) {
                addElementSmall(&validMoves, possibleCaptures.array[i]);
            }
        }
    } else {
        addElementSmall(&possiblePushes, pos + 8);
        switch (pos % 8){
            case 0: addElementSmall(&possibleCaptures,pos+9); break;
            case 7: addElementSmall(&possibleCaptures,pos+7); break;
            default: addElementSmall(&possibleCaptures,pos+7); addElementSmall(&possibleCaptures,pos+9);
        }
        if (pos >= 8 && pos < 16) { //Checks if the pawn has been moved out of the second rank
            addElementSmall(&possiblePushes, pos + 16);
        }
        for (int i = 0; i < possibleCaptures.size; i++){
            if(pawnCanCapture(board, 0, possibleCaptures.array[i])) {
                addElementSmall(&validMoves, possibleCaptures.array[i]);
            }
        }
    }

    bool isBlocked = false;
    int squareAheadOfPawn = 0;
    while (squareAheadOfPawn < possiblePushes.size && !isBlocked){
        if(isPawnNotBlocked(board, possiblePushes.array[squareAheadOfPawn])) {
            addElementSmall(&validMoves, possiblePushes.array[squareAheadOfPawn]);
            squareAheadOfPawn++;
        } else {
            isBlocked = true;
        }
    }

    addEnPassant(pos,prev,&validMoves,board[pos]);
    return validMoves;
}

FixedArray pMoves(const piece_t *board, int pos, int prev){
    FixedArray moves;
    initFixedArray(&moves);
    FixedArraySmall endpoints = pEndpoints(board,pos,prev);
    cast(&moves, &endpoints);
    return moves;
}