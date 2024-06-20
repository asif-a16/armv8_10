#include "chess_library/chess_lib.h"
#include "chess_library/utils/arrays.h"
#include "delays.h"
#include "display.h"
#include "gpio.h"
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

void update_changed_squares(FixedArray* validmoves) {
  int square_size = (WIDTH < HEIGHT) ? WIDTH / 8 : HEIGHT / 8;
  for (int i = 0; i < validmoves->size; i++) {
    int square = validmoves->array[i];
    int x = (square % 8) * square_size;
    int y = (7 - square / 8) * square_size;
    graphics_update(x, y, square_size, square_size);
  }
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

  draw_state(&state, &validmoves);
  graphics_update(0, 0, WIDTH, HEIGHT);

  while (1) {
    int p = await_chess_input();
    if (p == -1) {
      continue;
    }
    FixedArray valid;
    initFixedArray(&valid);
    get_moves(&valid, p, &state);
    if (valid.size == 0) {
      // wait_msec(1000000);
      continue;
    }
    draw_state(&state, &valid);
    // rect(0, 0, 100, 50, 0x000000);
    // string_builder_t sb;
    // string_builder_init(&sb, 0, 0, 0xFF0000);
    // string_builder_append_int(&sb, p);
    // print_string(&sb);
    // graphics_update(0, 0, 100, 50);
    update_changed_squares(&valid);

    // wait_msec(1000000);
  }

  return 0;
}