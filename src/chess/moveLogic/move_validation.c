#include "move_validation.h"
#include <stdbool.h>
#define blackMask 0b1000
#include "move_validation.h"
#include "king_moves.h"


int validateMove(const piece_t *board, piece_t piece, int endPos) { //Checks if the move goes to a square occupied by the same piece
    if (board[endPos] == x) {
        return 1;
    }

    if (piece & blackMask) { //Checks if the piece is black
        if (board[endPos] & blackMask){
            return 0;
        } else {
            return 2;
        }
    } else {
        if (board[endPos] & blackMask){
            return 2;
        } else {
            return 0;
        }
    }
}

bool isValidMove(const GameState *state, Move move) {
    if (validateMove(state->board, move.pieceToMove, move.endPos)) {
        FixedArray possibleMoves = getMoves(state->board,move.pieceToMove,move.strtPos,state->previousMove);

        if (move.pieceToMove == K) {
            if (whiteCanCastleShort(*state)) {
                addElement(&possibleMoves, 6);
            }
            if (whiteCanCastleLong(*state)) {
                addElement(&possibleMoves, 2);
            }
        }
        if (move.pieceToMove == k) {
            if (blackCanCastleShort(*state)) {
                addElement(&possibleMoves, 62);
            }
            if (blackCanCastleLong(*state)) {
                addElement(&possibleMoves, 58);
            }
        }

        printf("Possible Moves ");
        printArray(&possibleMoves); // testing
        return isInArray(&possibleMoves, move.endPos);
    } else return false;
}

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

bool directionalValidation(const piece_t *board, int startpos, int endpos, dir_t direction, int turn){
    int directionPositions[] = {
        startpos+direction,
        startpos+(2*direction),
        startpos+(3*direction),
        startpos+(4*direction),
        startpos+(5*direction),
        startpos+(6*direction),
        startpos+(7*direction)
    };
    bool found = false;
    for (int i = 0; i < 7; i++) {
        if (directionPositions[i]==endpos) {
            found = true;
        }
    }
    if (!found) { return found; }
    switch (direction){
        case North:
            if (startpos >= 56 && startpos < 64) { return false; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] > 63) { directionPositions[i] = -1; break; }
            } break;
        case NorthEast:
            if ((startpos >= 56 && startpos < 64) || (startpos % 8 == 7)) { return false; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] > 63 || directionPositions[i] % 8 == 0) { directionPositions[i] = -1; break; }
            } break;
        case East:
            if (startpos % 8 == 7) { return false; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] % 8 == 0) { directionPositions[i] = -1; break; }
            } break;
        case SouthEast:
            if (startpos % 8 == 7 || (startpos >= 0 && startpos < 8)) { return false; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] % 8 == 0 || directionPositions[i] < 0) { directionPositions[i] = -1; break; }
            } break;
        case South:
            if (startpos >= 0 && startpos < 8) { return false; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] < 0) { directionPositions[i] = -1; break; }
            } break;
        case SouthWest:
            if (startpos % 8 == 0 || (startpos >= 0 && startpos < 8)) { return false; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] % 8 == 7 || directionPositions[i] < 0) { directionPositions[i] = -1; break; }
            } break;
        case West:
            if (startpos % 8 == 0) { return false; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] % 8 == 7) { directionPositions[i] = -1; break; }
            } break;
        case NorthWest:
            if (startpos % 8 == 0 || (startpos >= 56 && startpos < 64)) { return false; }
            for (int i = 0; i < 7; i++){
                if (directionPositions[i] % 8 == 7 || directionPositions[i] > 63) { directionPositions[i] = -1; break; }
            } break;
        default: break;
    }
    bool valid = true;
    int i = 0;
    while (valid && i < 7){
        if (directionPositions[i] == -1) { valid = false; break;}
        if (directionPositions[i] > 63 || directionPositions[i] < 0) { directionPositions[i] = -1; break; }
        i++;
    }
    found = false;
    i = 0;
    while (!found && i < 7) {
        if (directionPositions[i] == -1) { return false; }
        if (endpos == directionPositions[i]){
            if (!(board[directionPositions[i]]&0b10000)) {
                if (turn == 0) {if (board[directionPositions[i]]&0b1000) {found = true;}}
                else {if (!(board[directionPositions[i]]&0b11000)) {found = true;}}
            } else { found = true; }
        } else {if (!(board[directionPositions[i]]&0b10000)) { return false; }}
        i++;
    }
    return found;
}