// #include "chess_library/chess_lib.h"
#include "graphics.h"
#include "uart.h"

#define WIDTH 480
#define HEIGHT 320

int main() {
  graphics_init();
  uart_init();
  uart_puts("Hello, World!\n");
  // GameState state = initializeGameState();
  uart_puts("Game state initialized\n");
  // draw_state(&state);
  graphics_update(0, 0, WIDTH, HEIGHT);

  return 0;
}