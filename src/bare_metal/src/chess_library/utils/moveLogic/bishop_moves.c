#include "bishop_moves.h"

#include <stdlib.h>

#include "move_validation.h"

void bMoves(FixedArray *validMoves, piece_t *board, int pos) {
  initFixedArray(validMoves);
  directionalValidation(board, pos, NorthEast, validMoves);
  directionalValidation(board, pos, SouthEast, validMoves);
  directionalValidation(board, pos, SouthWest, validMoves);
  directionalValidation(board, pos, NorthWest, validMoves);
}

void bEndpoints(FixedArraySmall *endpoints, piece_t *board, int pos) {
  initFixedArraySmall(endpoints);
  directionalEndpoint(board, pos, NorthEast, endpoints);
  directionalEndpoint(board, pos, SouthEast, endpoints);
  directionalEndpoint(board, pos, SouthWest, endpoints);
  directionalEndpoint(board, pos, NorthWest, endpoints);
}