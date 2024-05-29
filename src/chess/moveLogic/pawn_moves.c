#include "pawn_moves.h"
#include <stdbool.h>
#include "move_validation.h"

bool whitePawnIsOnOriginalRank(int pos) {
    return (pos >= 8 && pos < 16);
}

bool blackPawnIsOnOriginalRank(int pos) {
    return (pos >= 48 && pos < 56);
}

FixedArray possibleWhitePawnMoves(piece_t *board, piece_t pawn, int pos, int prev) { //Return a list of possible moves for that singular pawn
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
    for (int i = 0; i < sizeof(possibleCaptures)/sizeof(int); i++){
        if(pawnCanCapture(board, 0, possibleCaptures[i])) {
            addElement(&validMoves, possibleCaptures[i]);
        }
    }
    for (int i = 0; i < sizeof(possibleCaptures)/sizeof(int); i++){
        if(whiteCanEnPassant(possibleCaptures[i], prev)) {
            addElement(&validMoves, possibleCaptures[i]);
        }
    }
    return validMoves;
}

FixedArray possibleBlackPawnMoves(piece_t *board, piece_t pawn, int pos, int prev) { //Return a list of possible moves for that singular pawn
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

    for (int i = 0; i < sizeof(possibleCaptures)/sizeof(int); i++){
        if(pawnCanCapture(board, pawn, possibleCaptures[i])) {
            addElement(&validMoves, possibleCaptures[i]);
        }
    }
    for (int i = 0; i < sizeof(possibleCaptures)/sizeof(int); i++){
        if(blackCanEnPassant(possibleCaptures[i], prev)) {
            addElement(&validMoves, possibleCaptures[i]);
        }
    }
    
    return validMoves;
}