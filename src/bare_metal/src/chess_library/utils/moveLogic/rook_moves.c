#include "rook_moves.h"

#include <stdlib.h>

void rMoves(FixedArray *validMoves, piece_t *board, int pos) {
  initFixedArray(validMoves);
  directionalValidation(board, pos, North, validMoves);
  directionalValidation(board, pos, East, validMoves);
  directionalValidation(board, pos, South, validMoves);
  directionalValidation(board, pos, West, validMoves);
}

void rEndpoints(FixedArraySmall *endpoints, piece_t *board, int pos) {
  initFixedArraySmall(endpoints);
  directionalEndpoint(board, pos, North, endpoints);
  directionalEndpoint(board, pos, East, endpoints);
  directionalEndpoint(board, pos, South, endpoints);
  directionalEndpoint(board, pos, West, endpoints);
}