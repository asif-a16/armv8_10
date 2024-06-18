#include "chess_library/chess_lib.h"
#include "delays.h"
#include "graphics.h"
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

  move(&state, 12, 28);
  move(&state, 52, 36);
  move(&state, 5, 26);
  move(&state, 51, 43);
  move(&state, 3, 39);
  move(&state, 57, 42);
  move(&state, 39, 53);

  return 0;
}