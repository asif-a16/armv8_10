#ifndef ARMV8_10_MOVE_VALIDATION_H
#define ARMV8_10_MOVE_VALIDATION_H
#include "../board.h"
#include <stdbool.h>
#include "../arrays.h"

typedef enum {
    North     = 8,
    NorthEast = 9,
    East      = 1,
    SouthEast = -7,
    South     = -8,
    SouthWest = -9,
    West      = -1,
    NorthWest = 7
} dir_t;

int validMove(const piece_t *board, piece_t piece, int endPos);
bool directionalValidation(piece_t *board, int startpos, int endpos, dir_t direction, int turn);
bool isPawnNotBlocked(const piece_t *board, int pos);
int pawnCanCapture(const piece_t *board, piece_t pawn, int potentialEnemyPos);
int wEnPassant(piece_t *board, piece_t pawn, int pos, int prev);
int bEnPassant(piece_t *board, piece_t pawn, int pos, int prev);
void removePiece(piece_t *board, int pos);
void addPiece(piece_t *board, int piece, int pos);



#endif //ARMV8_10_MOVE_VALIDATION_H
