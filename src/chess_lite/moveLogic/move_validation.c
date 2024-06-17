#include "move_validation.h"
#include <stdbool.h>
#define blackMask 0b1000


int validateMove(const piece_t *board, int startpos, int endpos) { //Checks if the move goes to a square occupied by the same piece
    if (board[endpos] == x) {
        return 1;
    }

    if (board[startpos] & blackMask) { //Checks if the piece is black
        if (board[endpos] & blackMask){
            return 0;
        } else {
            return 2;
        }
    } else {
        if (board[endpos] & blackMask){
            return 2;
        } else {
            return 0;
        }
    }
}

// bool isValidMove(const GameState *state, Move move) {
//     if (validateMove(state->board, move.pieceToMove, move.endPos)) {
//         FixedArray possibleMoves = getPossibleMoves(state->board,move.pieceToMove,move.strtPos,state->previousMove);

//         if (move.pieceToMove == K) {
//             if (whiteCanCastleShort(*state, move)) {
//                 addElement(&possibleMoves, 6);
//             }
//             if (whiteCanCastleLong(*state, move)) {
//                 addElement(&possibleMoves, 2);
//             }

//         }

//         printf("Possible Moves ");
//         printValidMoves(possibleMoves); // testing
//         return isInArray(&possibleMoves, move.endPos);
//     } else return false;
// }

bool isPawnNotBlocked(const piece_t *board, int pos) {
    return board[pos] & 0b10000;
}

int pawnCanCapture(const piece_t *board, piece_t pawn, int potentialEnemyPos) {
    bool isEnemyPositionEmpty = board[potentialEnemyPos] & 0b10000;
    if (isEnemyPositionEmpty) return false;

    bool isPieceBlack = pawn & blackMask;
    bool potentialEnemyPieceIsBlack = board[potentialEnemyPos] & blackMask;
    if (isPieceBlack) {
        return !potentialEnemyPieceIsBlack;
    } else return potentialEnemyPieceIsBlack;
}

int whiteCanEnPassant(int posAfterEnPassanting, int prev) { //prev is the last double whitePawn push position
    if (posAfterEnPassanting >= 40 && posAfterEnPassanting < 48) {
        return (posAfterEnPassanting - 8 == prev);
    }
    return 0;
}

int blackCanEnPassant(int posAfterEnPassanting, int prev) { //prev is the last double blackPawn push position
    if (posAfterEnPassanting >= 16 && posAfterEnPassanting < 24) {
        return (posAfterEnPassanting + 8 == prev);
    } else {
        return 0;
    }
}

void removePiece(piece_t *board, int pos) {
    board[pos] = 16;
}

void addPiece(piece_t *board, int piece, int pos) {
    board[pos] = piece;
}

bool positionIsEmpty(const piece_t *board, int pos) {
    return board[pos] & 0b10000;
}

void directionalValidation(const piece_t *board, int pos, dir_t direction, FixedArray *moves){
    int directionPositions[] = {
            pos+direction,
            pos+(2*direction),
            pos+(3*direction),
            pos+(4*direction),
            pos+(5*direction),
            pos+(6*direction),
            pos+(7*direction)
    };
    switch (direction){
        case North:
            if (pos >= 56 && pos < 64) { return; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] > 63) { directionPositions[i] = -1; break; }
            } break;
        case NorthEast:
            if ((pos >= 56 && pos < 64) || (pos % 8 == 7)) { return; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] > 63 || directionPositions[i] % 8 == 0) { directionPositions[i] = -1; break; }
            } break;
        case East:
            if (pos % 8 == 7) { return; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] % 8 == 0) { directionPositions[i] = -1; break; }
            } break;
        case SouthEast:
            if (pos % 8 == 7 || (pos >= 0 && pos < 8)) { return; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] % 8 == 0 || directionPositions[i] < 0) { directionPositions[i] = -1; break; }
            } break;
        case South:
            if (pos >= 0 && pos < 8) { return; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] < 0) { directionPositions[i] = -1; break; }
            } break;
        case SouthWest:
            if (pos % 8 == 0 || (pos >= 0 && pos < 8)) { return; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] % 8 == 7 || directionPositions[i] < 0) { directionPositions[i] = -1; break; }
            } break;
        case West:
            if (pos % 8 == 0) { return; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] % 8 == 7) { directionPositions[i] = -1; break; }
            } break;
        case NorthWest:
            if (pos % 8 == 0 || (pos >= 56 && pos < 64)) { return; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] % 8 == 7 || directionPositions[i] > 63) { directionPositions[i] = -1; break; }
            } break;
        default: break;
    }
    for (int i = 0; i < 7; i++){
        if (directionPositions[i] == -1) { return; }
        if (board[directionPositions[i]]&0b10000) {
            addElement(moves, directionPositions[i]);
        } else if ((board[pos]&0b1000 && !(board[directionPositions[i]]&0b1000)) ||
                   (!(board[pos]&0b1000) && board[directionPositions[i]]&0b1000)) {
            addElement(moves, directionPositions[i]);
            return;
        } else {
            return;
        }
    }
}

void directionalEndpoint(const piece_t *board, int pos, dir_t dir, FixedArraySmall *endpoints){
    int directionPositions[] = {
            pos+dir,
            pos+(2*dir),
            pos+(3*dir),
            pos+(4*dir),
            pos+(5*dir),
            pos+(6*dir),
            pos+(7*dir)
    };
    switch (dir){
        case North:
            if (pos >= 56 && pos < 64) { return; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] > 63) { directionPositions[i] = -1; break; }
            } break;
        case NorthEast:
            if ((pos >= 56 && pos < 64) || (pos % 8 == 7)) { return; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] > 63 || directionPositions[i] % 8 == 0) { directionPositions[i] = -1; break; }
            } break;
        case East:
            if (pos % 8 == 7) { return; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] % 8 == 0) { directionPositions[i] = -1; break; }
            } break;
        case SouthEast:
            if (pos % 8 == 7 || (pos >= 0 && pos < 8)) { return; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] % 8 == 0 || directionPositions[i] < 0) { directionPositions[i] = -1; break; }
            } break;
        case South:
            if (pos >= 0 && pos < 8) { return; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] < 0) { directionPositions[i] = -1; break; }
            } break;
        case SouthWest:
            if (pos % 8 == 0 || (pos >= 0 && pos < 8)) { return; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] % 8 == 7 || directionPositions[i] < 0) { directionPositions[i] = -1; break; }
            } break;
        case West:
            if (pos % 8 == 0) { return; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] % 8 == 7) { directionPositions[i] = -1; break; }
            } break;
        case NorthWest:
            if (pos % 8 == 0 || (pos >= 56 && pos < 64)) { return; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] % 8 == 7 || directionPositions[i] > 63) { directionPositions[i] = -1; break; }
            } break;
        default: break;
    }
    int endpoint = -1;
    for (int i = 0; i < 7; i++) {
        if (directionPositions[i] == -1) {
            break;
        }
        if (board[directionPositions[i]]&0b10000) {
            endpoint = directionPositions[i];
        } else {
            if ((board[pos]&0b1000 && !(board[directionPositions[i]]&0b1000)) ||
                (!(board[pos]&0b1000) && board[directionPositions[i]]&0b1000)) {
                endpoint = directionPositions[i];
                addElementSmall(endpoints,endpoint);
                return;
            } else {
                break;
            }
        }
    }
    if (endpoint != -1) {
        addElementSmall(endpoints, endpoint);
    }
}