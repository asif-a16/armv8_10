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

void addPossibleWhiteEnPassantToArray(int pos, int prev, FixedArray *arrayToAddTo, GameState *state) {
    int possibleCaptures[] = {pos + 7, pos + 9};

    for (int i = 0; i < 2; i++) {
        if (whiteCanEnPassant(possibleCaptures[i], prev)) {
            state->wCanEnPassant = true;
            state->whiteEnPassantPos = possibleCaptures[i];
            addElement(arrayToAddTo, possibleCaptures[i]);
        }
    }
}

void addPossibleBlackEnPassantToArray(int pos, int prev, FixedArray *arrayToAddTo, GameState *state) {
    int possibleCaptures[] = {pos - 7, pos - 9};

    for (int i = 0; i < 2; i++) {
        if (blackCanEnPassant(possibleCaptures[i], prev)) {
            state->bCanEnPassant = true;
            state->blackEnPassantPos = possibleCaptures[i];
            addElement(arrayToAddTo, possibleCaptures[i]);
        }
    }
}

FixedArray allPossibleWhitePawnMoves(const piece_t *board, int pos, int prev, GameState *state) { //Return a list of possible moves for that singular pawn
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
    addPossibleWhiteEnPassantToArray(pos, prev, &validMoves, state);
    return validMoves;
}

FixedArray allPossibleBlackPawnMoves(const piece_t *board, int pos, int prev, GameState *state) { //Return a list of possible moves for that singular pawn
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
    addPossibleBlackEnPassantToArray(pos, prev, &validMoves, state);
    return validMoves;
}
