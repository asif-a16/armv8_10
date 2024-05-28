#ifndef ARMV8_10_MOVE_VALIDATION_H
#define ARMV8_10_MOVE_VALIDATION_H
#include "../board.h"
#include <stdbool.h>

int validMove(const piece_t *board, piece_t piece, int endPos);
bool isPawnNotBlocked(const piece_t *board, int pos);
int pawnTake(const piece_t *board, piece_t pawn, int pos);
int wEnPassant(piece_t *board, piece_t pawn, int pos, int prev);
int bEnPassant(piece_t *board, piece_t pawn, int pos, int prev);
void removePiece(piece_t *board, int pos);
void addPiece(piece_t *board, int piece, int pos);

typedef enum {
    N  = 8,
    NE = 9,
    E  = 1,
    SE = -7,
    S  = -8,
    SW = -9,
    W  = -1,
    NW = 7
} dir_t;

#endif //ARMV8_10_MOVE_VALIDATION_H
