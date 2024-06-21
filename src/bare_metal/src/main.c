#include "chess_library/chess_lib.h"
#include "chess_library/utils/arrays.h"
#include "chess_library/utils/my_string.h"
#include "chess_library/utils/piece_t.h"
#include "delays.h"
#include "display.h"
#include "graphics.h"
#include "input.h"
#include "uart.h"

void update_changed_squares(FixedArray* validmoves) {
  for (int i = 0; i < validmoves->size; i++) {
    int square = validmoves->array[i];
    int x = (square % 8) * SQUARE_SIZE;
    int y = (7 - square / 8) * SQUARE_SIZE;
    graphics_update(x, y, SQUARE_SIZE, SQUARE_SIZE);
  }
}

int pick_start_square(GameState* state, FixedArray* previousvalidmoves) {
  while (1) {
    int p = await_chess_input();
    if (p == -1) {
      continue;
    }
    FixedArray valid;
    get_moves(&valid, p, state);
    if (valid.size == 0) {
      continue;
    }

    draw_state(state, &valid);

    FixedArray diff;
    symmetricDifference(&diff, &valid, previousvalidmoves);
    update_changed_squares(&diff);
    copyArray(previousvalidmoves, &valid);

    return p;
  }
}

int pick_end_square(GameState* state, FixedArray* previousvalidmoves) {
  while (1) {
    int p = await_chess_input();
    if (p == -1) {
      continue;
    }
    if (isInArray(previousvalidmoves, p)) {
      return p;
    }
    return -1;
  }
}

void get_reason_string(char** reason, GameEnd endReason) {
  switch (endReason) {
    case Stalemate:
      *reason = "Stalemate";
      break;
    case Checkmate:
      *reason = "Checkmate";
      break;
    case InsufficientMaterial:
      *reason = "Insufficient Material";
      break;
    case FiftyMoveRule:
      *reason = "Fifty Move Rule";
      break;
    case ThreeFoldRepetition:
      *reason = "Three Fold Repetition";
      break;
    case Draw:
      *reason = "Draw";
      break;
    case Resignation:
      *reason = "Resignation";
      break;
    default:
      *reason = "Unknown";
      break;
  }
}

int main() {
  graphics_init();
  uart_init();
  GameState state;
  initializeGameState(&state);

  FixedArray empty;
  initFixedArray(&empty);

  FixedArray previousvalidmoves;
  initFixedArray(&previousvalidmoves);

  draw_state(&state, &empty);
  graphics_update(0, 0, WIDTH, HEIGHT);

  while (1) {
    int start = pick_start_square(&state, &previousvalidmoves);
    int end = pick_end_square(&state, &previousvalidmoves);
    if (end == -1) {
      draw_state(&state, &empty);
      update_changed_squares(&previousvalidmoves);
      fullyClearFixedArray(&previousvalidmoves);
      resetBoardState(&state);
      while (is_touching());
      continue;
    }

    executeMove(end, &state);
    if (state.promotePawn) {
      promotePawn(&state, state.currentPlayer ? q : Q);
    }
    updatePostMove(&state);

    draw_state(&state, &empty);
    addElement(&previousvalidmoves, start);
    addElement(&previousvalidmoves, end);
    if (state.extra_update[0] != 64) {
      addElement(&previousvalidmoves, state.extra_update[0]);
    }
    if (state.extra_update[1] != 64) {
      addElement(&previousvalidmoves, state.extra_update[1]);
    }
    update_changed_squares(&previousvalidmoves);
    graphics_update(HEIGHT, 0, WIDTH - HEIGHT, HEIGHT);
    fullyClearFixedArray(&previousvalidmoves);
    reset_special_update_squares(&state);

    if (state.endReason != None) {
      char* reason;
      get_reason_string(&reason, state.endReason);

      char* final = "";
      my_strcat(final, reason);
      my_strcat(final, "\n");

      if (state.endReason == Checkmate) {
        my_strcat(final, state.currentPlayer ? "White" : "Black");
        my_strcat(final, " wins");
      } else {
        my_strcat(final, "Draw");
      }

      draw_centered_string(final, HEIGHT / 2, HEIGHT / 2, TEXT_NORMAL, 0, 10);
      break;
    }
  }

  return 0;
}