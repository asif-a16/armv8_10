#include "chess_library/chess_lib.h"
#include "chess_library/utils/arrays.h"
#include "delays.h"
#include "display.h"
#include "graphics.h"
#include "input.h"
#include "uart.h"

#define WIDTH 480
#define HEIGHT 320

void move(GameState* state, int start, int end) {
  FixedArray validmoves;
  get_moves(&validmoves, start, state);
  executeMove(end, state);
  updatePostMove(state);

  draw_state(state, &validmoves);
  graphics_update(0, 0, WIDTH, HEIGHT);

  wait_msec(1000000);
}

int main() {
  graphics_init();
  uart_init();
  GameState state;
  initializeGameState(&state);

  FixedArray validmoves;
  initFixedArray(&validmoves);

  FixedArray previousvalidmoves;
  initFixedArray(&previousvalidmoves);

  // draw_state(&state, &validmoves);
  graphics_update(0, 0, WIDTH, HEIGHT);

  int square_size = (WIDTH < HEIGHT) ? WIDTH / 8 : HEIGHT / 8;

  // while (1) {
  int start = -1;
  while (start == -1) {
    if (is_touching()) {
      wait_msec(10000);
      if (!is_touching()) {
        continue;
      }

      coord_t p = await_chess_input();
      rect(0, 0, 10, 10, 0x0000FF);
      graphics_update(0, 0, 10, 10);
      rect(p.x - 5, p.y - 5, 10, 10, 0xFF0000);
      graphics_update(p.x - 5, p.y - 5, 10, 10);

      // rect(0, 0, 250, 50, 0x000000);
      // string_builder_t sb;
      // string_builder_init(&sb, 0, 0, TEXT_NORMAL);
      // string_builder_append(&sb, "x: ");
      // string_builder_append_byte(&sb, p.x >> 8);
      // string_builder_append(&sb, " ");
      // string_builder_append_byte(&sb, p.x & 0xFF);
      // string_builder_append(&sb, " ");
      // string_builder_append_int(&sb, p.x);
      // string_builder_append(&sb, "\ny: ");
      // string_builder_append_byte(&sb, p.y >> 8);
      // string_builder_append(&sb, " ");
      // string_builder_append_byte(&sb, p.y & 0xFF);
      // string_builder_append(&sb, " ");
      // string_builder_append_int(&sb, p.y);
      // print_string(&sb);
      // graphics_update(0, 0, 250, 50);

      while (is_touching()) {
        wait_msec(100);
      }
    } else {
      rect(0, 0, 10, 10, 0x000000);
      graphics_update(0, 0, 10, 10);
    }
  }

  draw_state(&state, &validmoves);
  FixedArray diff;
  symmetricDifference(&diff, &validmoves, &previousvalidmoves);
  for (int i = 0; i < diff.size; i++) {
    rect((diff.array[i] % 8) * square_size, (diff.array[i] / 8) * square_size, square_size, square_size, 0xFF0000);
    graphics_update((diff.array[i] % 8) * square_size, (diff.array[i] / 8) * square_size, square_size, square_size);
  }

  // }

  return 0;
}