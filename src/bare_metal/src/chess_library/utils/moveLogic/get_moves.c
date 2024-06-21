#include "get_moves.h"

#include <stdlib.h>

#include "bishop_moves.h"
#include "king_moves.h"
#include "knight_moves.h"
#include "pawn_moves.h"
#include "queen_moves.h"
#include "rook_moves.h"

void getPossibleMoves(FixedArray *possibleMoves, piece_t *board, int pos, int prevMove) {
  possibleMoves->size = 0;

  switch (board[pos]) {
    case P:
    case p:
      pMoves(possibleMoves, board, pos, prevMove);
      return;

    case Q:
    case q:
      qMoves(possibleMoves, board, pos);
      return;

    case N:
    case n:
      nMoves(possibleMoves, board, pos);
      return;

    case R:
    case r:
      rMoves(possibleMoves, board, pos);
      return;

    case B:
    case b:
      bMoves(possibleMoves, board, pos);
      return;

    case K:
    case k:
      kMoves(possibleMoves, board, pos);
    default:
  }
}

void getEndpoints(FixedArraySmall *endpoints, piece_t *board, int pos, int prevMove) {
  endpoints->size = 0;

  switch (board[pos]) {
    case P:
    case p:
      pEndpoints(endpoints, board, pos, prevMove);
      return;
    case Q:
    case q:
      qEndpoints(endpoints, board, pos);
      return;

    case N:
    case n:
      nEndpoints(endpoints, board, pos);
      return;

    case R:
    case r:
      rEndpoints(endpoints, board, pos);
      return;

    case B:
    case b:
      bEndpoints(endpoints, board, pos);
      return;

    case K:
    case k:
      kEndpoints(endpoints, board, pos);
    default:
  }
}

void allEndpoints(FixedArrayLarge *endpoints, piece_t *board, int currentPlayer, int prev) {
  initFixedArrayLarge(endpoints);

  for (int i = 0; i < FULL_BOARD_SIZE; i++) {
    int currentPiece = board[i];
    if (currentPiece & 0b10000) {
      continue;
    }
    if ((currentPlayer && (currentPiece & 0b1000)) || (!currentPlayer && !(currentPiece & 0b1000))) {
      FixedArraySmall possiblePieceMoves;
      getEndpoints(&possiblePieceMoves, board, i, prev);
      mergeEndpoints(endpoints, &possiblePieceMoves);
    }
  }
}

int check_in_range(int pos) {
  return (pos > 63 || pos < 0);
}

int calculatePos(int rank, char file) {
  return (rank - 1) * 8 + file - 'a';
}

void copyBoard(piece_t dest[64], const piece_t src[64]) {
  for (int i = 0; i < 64; i++) {
    dest[i] = src[i];
  }
}
