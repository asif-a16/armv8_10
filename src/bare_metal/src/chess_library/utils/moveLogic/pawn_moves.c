#include "pawn_moves.h"

#include <stdbool.h>

#include "move_validation.h"

void addEnPassant(int pos, int prev, FixedArraySmall *possibleMoves, piece_t piece) {
    FixedArraySmall possibleEP;
    initFixedArraySmall(&possibleEP);
    if (piece & 0b1000) {
        switch (pos % 8) {
            case 0:
                addElementSmall(&possibleEP, pos - 7);
                break;
            case 7:
                addElementSmall(&possibleEP, pos - 9);
                break;
            default:
                addElementSmall(&possibleEP, pos - 7);
                addElementSmall(&possibleEP, pos - 9);
        }
        for (int i = 0; i < possibleEP.size; i++) {
            if (possibleEP.array[i] >= 16 && possibleEP.array[i] < 24 && possibleEP.array[i] + 8 == prev) {
                addElementSmall(possibleMoves, possibleEP.array[i]);
            }
        }
    } else {
        switch (pos % 8) {
            case 0:
                addElementSmall(&possibleEP, pos + 9);
                break;
            case 7:
                addElementSmall(&possibleEP, pos + 7);
                break;
            default:
                addElementSmall(&possibleEP, pos + 7);
                addElementSmall(&possibleEP, pos + 9);
        }
    for (int i = 0; i < 2; i++) {
        if (possibleEP.array[i] >= 40 && possibleEP.array[i] < 48 && possibleEP.array[i] - 8 == prev) {
            addElementSmall(possibleMoves, possibleEP.array[i]);
        }
    }
  }
}

void pEndpoints(FixedArraySmall *validMoves, const piece_t *board, int pos, int prev) {  // Return a list of possible moves for that singular pawn
  initFixedArraySmall(validMoves);

  FixedArraySmall possibleCaptures;
  initFixedArraySmall(&possibleCaptures);
  if (board[pos] & 0b1000) {  // Checks if the pawn is black
    switch (pos % 8) {
      case 0:
        addElementSmall(&possibleCaptures, pos - 7);
        break;
      case 7:
        addElementSmall(&possibleCaptures, pos - 9);
        break;
      default:
        addElementSmall(&possibleCaptures, pos - 7);
        addElementSmall(&possibleCaptures, pos - 9);
    }
    for (int i = 0; i < possibleCaptures.size; i++) {
      if (pawnCanCapture(board, 8, possibleCaptures.array[i])) {
        addElementSmall(validMoves, possibleCaptures.array[i]);
      }
    }
  } else {
    switch (pos % 8) {
      case 0:
        addElementSmall(&possibleCaptures, pos + 9);
        break;
      case 7:
        addElementSmall(&possibleCaptures, pos + 7);
        break;
      default:
        addElementSmall(&possibleCaptures, pos + 7);
        addElementSmall(&possibleCaptures, pos + 9);
    }
    for (int i = 0; i < possibleCaptures.size; i++) {
      if (pawnCanCapture(board, 0, possibleCaptures.array[i])) {
        addElementSmall(validMoves, possibleCaptures.array[i]);
      }
    }
  }

  addEnPassant(pos, prev, validMoves, board[pos]);
}

void pMoves(FixedArray *moves, const piece_t *board, int pos, int prev) {
  initFixedArray(moves);
  FixedArraySmall endpoints;
  pEndpoints(&endpoints, board, pos, prev);
  cast(moves, &endpoints);
  FixedArraySmall possiblePushes;
  initFixedArraySmall(&possiblePushes);
  if (board[pos] & 0b1000) {  // Checks if the pawn is black
      addElementSmall(&possiblePushes, pos - 8);
      if (pos >= 48 && pos < 56) {  // Checks if the pawn has been moved out of the seventh rank
          addElementSmall(&possiblePushes, pos - 16);
      }
  } else {
      addElementSmall(&possiblePushes, pos + 8);
      if (pos >= 8 && pos < 16) {  // Checks if the pawn has been moved out of the seventh rank
          addElementSmall(&possiblePushes, pos + 16);
      }
  }
    bool isBlocked = false;
    int squareAheadOfPawn = 0;
    while (squareAheadOfPawn < possiblePushes.size && !isBlocked) {
        if (isPawnNotBlocked(board, possiblePushes.array[squareAheadOfPawn])) {
            addElement(moves, possiblePushes.array[squareAheadOfPawn]);
            squareAheadOfPawn++;
        } else {
            isBlocked = true;
        }
    }
}