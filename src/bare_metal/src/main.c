#include "chess_library/chess_lib.h"
#include "chess_library/utils/arrays.h"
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
    initFixedArray(&valid);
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
      initFixedArray(&previousvalidmoves);
      while (is_touching());
      continue;
    }

    executeMove(end, &state);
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
    initFixedArray(&previousvalidmoves);
    reset_special_update_squares(&state);

    // rect(0, 0, 100, 50, 0x000000);
    // string_builder_t sb;
    // string_builder_init(&sb, 0, 0, 0xFF0000);
    // string_builder_append_int(&sb, diff.size);
    // print_string(&sb);
    // graphics_update(0, 0, 100, 50);
  }

  return 0;
}