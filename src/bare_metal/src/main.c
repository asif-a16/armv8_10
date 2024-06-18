#include "chess_library/chess_lib.h"
#include "graphics.h"
#include "uart.h"

#define WIDTH 480
#define HEIGHT 320

int main() {
  graphics_init();
  uart_init();
  GameState state;
  initializeGameState(&state);

  FixedArray validmoves;
  get_moves(&validmoves, 12, &state);

  executeMove(28, &state);

  draw_state(&state);
  graphics_update(0, 0, WIDTH, HEIGHT);

  return 0;
}