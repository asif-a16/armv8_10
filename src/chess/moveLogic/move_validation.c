#include "move_validation.h"
#include <stdbool.h>
#define find_black_mask 0b10000


int validMove(const piece_t *board, piece_t piece, int endPos) { //Checks if the move goes to a square occupied by the same piece
    if (board[endPos] == x) {
        return 1;
    }

    if (piece & find_black_mask) { //Checks if the piece is black
        if (board[endPos] & find_black_mask){
            return 0;
        } else {
            return 2;
        }
    } else {
        if (board[endPos] & find_black_mask){
            return 2;
        } else {
            return 0;
        }
    }
}

bool isPawnNotBlocked(const piece_t *board, int pos) {
    return board[pos] & find_black_mask;
}

int pawnTake(const piece_t *board, piece_t pawn, int pos) {
    if (pos >= 0 && pos < 64) {
        if (pawn & find_black_mask) { //Checks if the piece is black
            return !((board[pos]) & 0b11000);
        } else {
            return ((board[pos]) & find_black_mask);
        }
    }
    return 0;
}

int wEnPassant(piece_t *board, piece_t pawn, int pos, int prev) { //prev is the last double pawn push position
    if (pos >= 40 && pos < 48) {
        return (pos - 8 == prev);
    }
    return 0;
}

int bEnPassant(piece_t *board, piece_t pawn, int pos, int prev) { //prev is the last double pawn push position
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

void addPiece(piece_t *board, int piece, int pos) {
    board[pos] = piece;
}