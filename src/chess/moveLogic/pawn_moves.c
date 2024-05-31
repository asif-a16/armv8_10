#include "pawn_moves.h"
#include <stdbool.h>
#include "move_validation.h"

bool whitePawnIsOnOriginalRank(int pos) {
    return pos >= 8 && pos < 16;
}

bool pawnIsOnFinalRank(int pos) {
    return (pos >= 0 && pos < 8) || (pos >= 56 && pos < 64);
}

bool blackPawnIsOnOriginalRank(int pos) {
    return (pos >= 48 && pos < 56);
}

void addPossibleWhiteEnPassantToArray(int pos, int prev, FixedArray *arrayToAddTo) {
    int possibleCaptures[] = {pos + 7, pos + 9};

    for (int i = 0; i < 2; i++) {
        if (whiteCanEnPassant(possibleCaptures[i], prev)) {
            addElement(arrayToAddTo, possibleCaptures[i]);
        }
    }
}

void addPossibleBlackEnPassantToArray(int pos, int prev, FixedArray *arrayToAddTo) {
    int possibleCaptures[] = {pos - 7, pos - 9};

    for (int i = 0; i < 2; i++) {
        if (blackCanEnPassant(possibleCaptures[i], prev)) {
            addElement(arrayToAddTo, possibleCaptures[i]);
        }
    }
}

void addPossibleEnPassant(int pos, int prev, FixedArray *possibleMoves, piece_t piece){
    if (piece&0b1000) {
        int possibleCaptures[] = {pos - 7, pos - 9};

        for (int i = 0; i < 2; i++) {
            if (possibleCaptures[i] >= 16 && possibleCaptures[i] < 24 && possibleCaptures[i] + 8 == prev) {
                addElement(possibleMoves, possibleCaptures[i]);
            }
        }
    } else {
        int possibleCaptures[] = {pos + 7, pos + 9};

        for (int i = 0; i < 2; i++) {
            if (possibleCaptures[i] >= 40 && possibleCaptures[i] < 48 && possibleCaptures[i] - 8 == prev) {
                addElement(possibleMoves, possibleCaptures[i]);
            }
        }
    }
}

FixedArray allPossibleWhitePawnMoves(const piece_t *board, int pos, int prev) { //Return a list of possible moves for that singular pawn
    FixedArray validMoves;
    initFixedArray(&validMoves);

    FixedArray possiblePushes;
    initFixedArray(&possiblePushes);
    addElement(&possiblePushes, pos+8);

    int possibleCaptures[] = {pos+7, pos+9};
    bool pawnHasNotBeenMoved = pos >= 8 && pos < 16;
    if (pawnHasNotBeenMoved) {
        addElement(&possiblePushes, pos+16);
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
    for (int i = 0; i < 2; i++){
        if(pawnCanCapture(board, 0, possibleCaptures[i])) {
            addElement(&validMoves, possibleCaptures[i]);
        }
    }
    addPossibleWhiteEnPassantToArray(pos, prev, &validMoves);
    return validMoves;
}

FixedArray allPossibleBlackPawnMoves(const piece_t *board, int pos, int prev) { //Return a list of possible moves for that singular pawn
    FixedArray validMoves;
    initFixedArray(&validMoves);

    FixedArray possiblePushes;
    initFixedArray(&possiblePushes);
    addElement(&possiblePushes, pos-8);
    int possibleCaptures[] = {pos-7, pos-9};
    int pawnHasNotBeenMoved = pos >= 48 && pos < 56;
    if (pawnHasNotBeenMoved){
        addElement(&possiblePushes,pos-16);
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

    for (int i = 0; i < 2; i++){
        if(pawnCanCapture(board, 8, possibleCaptures[i])) {
            addElement(&validMoves, possibleCaptures[i]);
        }
    }
    addPossibleBlackEnPassantToArray(pos, prev, &validMoves);
    return validMoves;
}


FixedArray allPossiblePawnMoves(const piece_t *board, int pos, int prev) { //Return a list of possible moves for that singular pawn
    FixedArray validMoves;
    initFixedArray(&validMoves);

    FixedArray possiblePushes;
    initFixedArray(&possiblePushes);

    FixedArray possibleCaptures;
    initFixedArray(&possibleCaptures);

    if (board[pos]&0b1000) { //Checks if the pawn is black
        addElement(&possiblePushes, pos - 8);
        if (pos % 8 != 7) {
            addElement(&possibleCaptures,pos-7);
        }
        if (pos % 8 != 0){
            addElement(&possibleCaptures,pos-9);
        }
        if (pos >= 48 && pos < 56) { //Checks if the pawn has been moved out of the seventh rank
            addElement(&possiblePushes, pos - 16);
        }
        for (int i = 0; i < 2; i++){
            if(pawnCanCapture(board, 8, possibleCaptures.array[i])) {
                addElement(&validMoves, possibleCaptures.array[i]);
            }
        }
    } else {
        addElement(&possiblePushes, pos + 8);
        if (pos % 8 != 0) {
            addElement(&possibleCaptures,pos+7);
        }
        if (pos % 8 != 7){
            addElement(&possibleCaptures,pos+9);
        }
        if (pos >= 8 && pos < 16) { //Checks if the pawn has been moved out of the second rank
            addElement(&possiblePushes, pos + 16);
        }
        for (int i = 0; i < 2; i++){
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
