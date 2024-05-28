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

#endif //ARMV8_10_MOVE_VALIDATION_H
