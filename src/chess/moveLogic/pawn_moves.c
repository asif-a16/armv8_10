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
    int possibleCaptures[] = {pos + 7, pos + 9};

    for (int i = 0; i < 2; i++) {
        if (blackCanEnPassant(possibleCaptures[i], prev)) {
            addElement(arrayToAddTo, possibleCaptures[i]);
        }
    }
}

FixedArray allPossibleWhitePawnMoves(const piece_t *board, int pos, int prev) { //Return a list of possible moves for that singular pawn
    FixedArray validMoves;
    initFixedArray(&validMoves);

    FixedArray possiblePushes;
    initFixedArray(&possiblePushes);
    int possibleCaptures[2];
    bool pawnHasNotBeenMoved;

    if (white) {
        addElement(&possiblePushes, pos+8);
        possibleCaptures[0] = pos+7;
        possibleCaptures[1] = pos+9;
        pawnHasNotBeenMoved = pos >= 8 && pos < 16;
        if (pawnHasNotBeenMoved) {
            addElement(&possiblePushes, pos+16);
        }
    } else {
        addElement(&possiblePushes, pos-8);
        possibleCaptures[0] = pos-7;
        possibleCaptures[1] = pos-9;
        pawnHasNotBeenMoved = pos >= 48 && pos < 56;
        if (pawnHasNotBeenMoved) {
            addElement(&possiblePushes, pos-16);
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
    for (int i = 0; i < 2; i++){
        if(pawnCanCapture(board, 0, possibleCaptures[i])) {
            addElement(&validMoves, possibleCaptures[i]);
        }
    }
    addPossibleWhiteEnPassantToArray(pos, prev, &validMoves);
    return validMoves;
}

FixedArray bpmove(piece_t *board, piece_t pawn, int pos, int prev) { //Return a list of possible moves for that singular pawn
    FixedArray validmoves;
    initFixedArray(&validmoves);

    FixedArray possiblePushes;
    initFixedArray(&possiblePushes);
    addElement(&possiblePushes, pos-8);
    int possibleCaptures[] = {pos-7, pos-9};
    int pawnHasNotBeenMoved = pos >= 48 && pos < 56;
    if (pawnHasNotBeenMoved){
        addElement(&possiblePushes,pos-16);
    }
    //  safe
    //  printf("size of the array: %d\n",possiblePushes.size);
    //  printf("real: %ld\n",sizeof(possiblePushes)/sizeof(int)-sizeof(int));
    bool isBlocked = false;
    int squareAheadOfPawn = 0;
    while (squareAheadOfPawn < possiblePushes.size && !isBlocked){
        if(isPawnNotBlocked(board, possiblePushes.array[squareAheadOfPawn])) {
            addElement(&validmoves, possiblePushes.array[squareAheadOfPawn]);
            squareAheadOfPawn++;
        } else {
            isBlocked = true;
        }
    }
    //unsafe
    for (int i = 0; i < possiblePushes.size; i++){
        if(pawnTake(board,pawn,possibleCaptures[i])) {
            addElement(&validmoves,possibleCaptures[i]);
        }
    }
    for (int i = 0; i < possiblePushes.size; i++){
        if(bEnPassant(board,pawn,possibleCaptures[i],prev)) {
            addElement(&validmoves,possibleCaptures[i]);
        }
    }
    
    return validmoves;
}