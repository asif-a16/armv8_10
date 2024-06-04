#include <stdbool.h>
#include "../board.h"
#include "../arrays.h"
#include "get_moves.h"
#ifndef ARMV8_10_MOVE_VALIDATION_H
#define ARMV8_10_MOVE_VALIDATION_H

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

int validateMove(const piece_t *board, int startpos, int endpos);
void directionalValidation(const piece_t *board, int startpos, dir_t direction, FixedArray *moves);
void directionalEndpoint(const piece_t *board, int pos, dir_t dir, FixedArraySmall *endpoints);
bool isPawnNotBlocked(const piece_t *board, int pos);
int pawnCanCapture(const piece_t *board, piece_t pawn, int potentialEnemyPos);
int whiteCanEnPassant(int posAfterEnPassanting, int prev);
int blackCanEnPassant(int posAfterEnPassanting, int prev);
void removePiece(piece_t *board, int pos);
void addPiece(piece_t *board, int piece, int pos);
// bool isValidMove(const GameState *state, Move move);
bool positionIsEmpty(const piece_t *board, int pos);



#endif //ARMV8_10_MOVE_VALIDATION_H
