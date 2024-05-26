#include "board.h"
#include "arrays.h"

/*
To add:
    - Pawn captures
    - En-Passant
    - Double square initial pawn push
    - Checking Checks and Stale/Check mate
    - Promotions
    - Castling
*/


int validMove(piece_t *board, piece_t piece, int endPos){ //Checks if the move goes to a square occupied by the same piece
    if (endPos >= 0 && endPos < 64) { //Checks if the move is in the boundaries
        if (piece & 0b1000) { //Checks if the piece is black
            if (board[endPos] & 0b10000){
                return 1;
            } else if (board[endPos] & 0b1000){
                return 0;
            } else {
                return 2;
            }
        } else {
            if (board[endPos] & 0b10000) {
                return 1;
            } else if (board[endPos] & 0b1000){
                return 2;
            } else {
                return 0;
            }
        }
    } else {
        return 0;
    }
}

int pawnPush(piece_t *board, piece_t pawn, int pos){
    if (pos >= 0 && pos < 64) {
        if(board[pos] & 0b10000){
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

int pawnTake(piece_t *board, piece_t pawn, int pos){
    if (pos >= 0 && pos < 64) {
        if (pawn & 0b1000) { //Checks if the piece is black
            return !((board[pos]) & 0b11000);
        } else {
            return ((board[pos]) & 0b1000);
        }
    } else {
        return 0;
    }
}

int wEnPassant(piece_t *board, piece_t pawn, int pos, int prev){ //prev is the last double pawn push position
    if (pos >= 40 && pos < 48) {
        return (pos - 8 == prev);
    } else {
        return 0;
    }
}

int bEnPassant(piece_t *board, piece_t pawn, int pos, int prev){ //prev is the last double pawn push position
    int isInFourthRank = pos >= 16 && pos < 24;
    if (isInFourthRank) {
        return (pos + 8 == prev);
    } else {
        return 0;
    }
}

void removePiece(piece_t *board, int pos) {
    board[pos] = 16;
}

int *move(piece_t *board, int turn, int prev){
    return 0;
}

int *wpmove(piece_t *board, piece_t pawn, int pos, FixedArray *validmoves, int prev) { //Return a list of possible moves for that singular pawn
    FixedArray possiblePushes;
    initFixedArray(&possiblePushes);
    addElement(&possiblePushes, pos+8);

    int possibleCaptures[] = {pos+7, pos+9};
    int pawnHasNotBeenMoved = pos >= 8 && pos < 16;
    if (pawnHasNotBeenMoved) {
        addElement(&possiblePushes, pos+16);
        int isBlocked = 0;
        int i = 0;
        while (i < 2 && !isBlocked){
            if(pawnPush(board,pawn,possiblePushes.array[i])) {
                addElement(validmoves, possiblePushes.array[i]);
            } else {
                isBlocked = 1;
            }
        }
    }
    for (int i = 0; i < possiblePushes.size; i++){
        if(pawnPush(board,pawn,possiblePushes.array[i])) {
            addElement(validmoves,possiblePushes.array[i]);
        }
    }
    for (int i = 0; i < sizeof(possibleCaptures)/sizeof(int); i++){
        if(pawnTake(board,pawn,possibleCaptures[i])) {
            addElement(validmoves,possibleCaptures[i]);
        }
    }
    for (int i = 0; i < sizeof(possibleCaptures)/sizeof(int); i++){
        if(wEnPassant(board,pawn,possibleCaptures[i],prev)) {
            addElement(validmoves,possibleCaptures[i]);
        }
    }
    return validmoves;
}

int *bpmove(piece_t *board, piece_t pawn, int pos, FixedArray *validmoves, int prev){ //Return a list of possible moves for that singular pawn
    FixedArray possiblePushes;
    initFixedArray(&possiblePushes);
    addElement(&possiblePushes, pos-8);
    int possibleCaptures[] = {pos-7, pos-9};
    int pawnHasNotBeenMoved = pos >= 48 && pos < 56;
    if (pawnHasNotBeenMoved){
        addElement(&possiblePushes,pos-16);
        int isBlocked = 0;
        int i = 0;
        while (i < 2 && !isBlocked){
            if(pawnPush(board,pawn,possiblePushes.array[i])) {
                addElement(validmoves,possiblePushes.array[i]);
            } else {
                isBlocked = 1;
            }
        }
    }
    for (int i = 0; i < sizeof(possiblePushes)/sizeof(int); i++){
        if(pawnPush(board,pawn,possiblePushes.array[i])) {
            addElement(validmoves,possiblePushes.array[i]);
        }
    }
    for (int i = 0; i < sizeof(possibleCaptures)/sizeof(int); i++){
        if(pawnTake(board,pawn,possibleCaptures[i])) {
            addElement(validmoves,possibleCaptures[i]);
        }
    }
    for (int i = 0; i < sizeof(possibleCaptures)/sizeof(int); i++){
        if(bEnPassant(board,pawn,possibleCaptures[i],prev)) {
            addElement(validmoves,possibleCaptures[i]);
        }
    }
    return validmoves;
}

int *nmove(piece_t *board, piece_t knight, int pos, int *validmoves, int *validMovesSize){
    int possiblemoves[] = {pos+17,pos+10,pos-6,pos-15,pos-17,pos-10,pos+6,pos+15};

    for (int i = 0; i < sizeof(possiblemoves)/sizeof(int); i++){
        if(validMove(board,knight,possiblemoves[i])) {addElement(validmoves,validMovesSize,28,possiblemoves[i]);}
    }
    return validmoves;
}

int *rmove(piece_t *board, piece_t rook, int pos, int *validmoves, int *validMovesSize){
    int NPossibleMoves[] = {pos+8,pos+16,pos+24,pos+32,pos+40,pos+48,pos+56};
    int EPossibleMoves[] = {pos+1,pos+2, pos+3, pos+4, pos+5, pos+6, pos+7};
    int SPossibleMoves[] = {pos-8,pos-16,pos-24,pos-32,pos-40,pos-48,pos-56};
    int WPossibleMoves[] = {pos-1,pos-2, pos-3, pos-4, pos-5, pos-6, pos-7};
    int isBlocked = 0;
    int i = 0;
    int temp = 0;
    while (!isBlocked && i < 8){
        temp = validMove(board,rook,NPossibleMoves[i]);
        switch (temp) {
            case 0: isBlocked = 1;
            case 1: addElement(validmoves,validMovesSize,28,NPossibleMoves[i]);
            case 2: addElement(validmoves,validMovesSize,28,NPossibleMoves[i]); isBlocked = 1;
        }
    }
    while (!isBlocked && i < 8){
        temp = validMove(board,rook,EPossibleMoves[i]);
        switch (temp) {
            case 0: isBlocked = 1;
            case 1: addElement(validmoves,validMovesSize,28,EPossibleMoves[i]);
            case 2: addElement(validmoves,validMovesSize,28,EPossibleMoves[i]); isBlocked = 1;
        }
    }
    while (!isBlocked && i < 8){
        temp = validMove(board,rook,SPossibleMoves[i]);
        switch (temp) {
            case 0: isBlocked = 1;
            case 1: addElement(validmoves,validMovesSize,28,SPossibleMoves[i]);
            case 2: addElement(validmoves,validMovesSize,28,SPossibleMoves[i]); isBlocked = 1;
        }
    }
    while (!isBlocked && i < 8){
        temp = validMove(board,rook,WPossibleMoves[i]);
        switch (temp) {
            case 0: isBlocked = 1;
            case 1: addElement(validmoves,validMovesSize,28,WPossibleMoves[i]);
            case 2: addElement(validmoves,validMovesSize,28,WPossibleMoves[i]); isBlocked = 1;
        }
    }
    return validmoves;
}

int *bmove(piece_t *board, piece_t bishop, int pos, FixedArray *validmoves, int *validMovesSize){
    int possiblemoves[] = {
        pos+9,pos+18,pos+27,pos+36,pos+45,pos+54,pos+63,
        pos-7,pos-14,pos-21,pos-28,pos-35,pos-42,pos-49,
        pos-9,pos-18,pos-27,pos-36,pos-45,pos-54,pos-63,
        pos+7,pos+14,pos+21,pos+28,pos+35,pos+42,pos+49
    };
    int NEPossibleMoves[] = {pos+9,pos+18,pos+27,pos+36,pos+45,pos+54,pos+63};
    int SEPossibleMoves[] = {pos-7,pos-14,pos-21,pos-28,pos-35,pos-42,pos-49};
    int SWPossibleMoves[] = {pos-9,pos-18,pos-27,pos-36,pos-45,pos-54,pos-63};
    int NWPossibleMoves[] = {pos+7,pos+14,pos+21,pos+28,pos+35,pos+42,pos+49};
    int isBlocked = 0;
    int i = 0;
    int temp = 0;
    while (!isBlocked && i < 8){
        temp = validMove(board,bishop,NEPossibleMoves[i]);
        switch (temp) {
            case 0: isBlocked = 1;
            case 1: addElement(validmoves,validMovesSize,28,NEPossibleMoves[i]);
            case 2: addElement(validmoves,validMovesSize,28,NEPossibleMoves[i]); isBlocked = 1;
        }
    }
    while (!isBlocked && i < 8){
        temp = validMove(board,bishop,SEPossibleMoves[i]);
        switch (temp) {
            case 0: isBlocked = 1;
            case 1: addElement(validmoves,validMovesSize,28,SEPossibleMoves[i]);
            case 2: addElement(validmoves,validMovesSize,28,SEPossibleMoves[i]); isBlocked = 1;
        }
    }
    while (!isBlocked && i < 8){
        temp = validMove(board,bishop,SWPossibleMoves[i]);
        switch (temp) {
            case 0: isBlocked = 1;
            case 1: addElement(validmoves,validMovesSize,28,SWPossibleMoves[i]);
            case 2: addElement(validmoves,validMovesSize,28,SWPossibleMoves[i]); isBlocked = 1;
        }
    }
    while (!isBlocked && i < 8){
        temp = validMove(board,bishop,NWPossibleMoves[i]);
        switch (temp) {
            case 0: isBlocked = 1;
            case 1: addElement(validmoves,validMovesSize,28,NWPossibleMoves[i]);
            case 2: addElement(validmoves,validMovesSize,28,NWPossibleMoves[i]); isBlocked = 1;
        }
    }
    return validmoves;
}

int *qmove(piece_t *board, piece_t queen, int pos, int *validmoves, int *validMovesSize){ //Return a list... singular queen etc.
    return mergeArrays(bmove(board,queen,pos, validmoves, validMovesSize),rmove(board,queen,pos, validmoves, validMovesSize));
}

int *kmove(piece_t *board, piece_t king, int pos, int *validmoves, int *validMovesSize){
    int possiblemoves[] = {pos+8,pos+9,pos+1,pos-7,pos-8,pos-9,pos-1,pos+7};

    for (int i = 0; i < sizeof(possiblemoves)/sizeof(int); i++){
        if(validMove(board,king,possiblemoves[i])) {addElement(validmoves,validMovesSize,28,possiblemoves[i]);}
    }
    return validmoves;
}