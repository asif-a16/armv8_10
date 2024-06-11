#include "graphics.h"

#include <stdint.h>

#include "display.h"

uint8_t BUFFER[3 * WIDTH * HEIGHT];

void rect(int x, int y, int w, int h, int color) {
  uint8_t r = RED(color);
  uint8_t g = GREEN(color);
  uint8_t b = BLUE(color);

  for (int sy = 0; sy < h; sy++) {
    for (int sx = 0; sx < w; sx++) {
      int px = x + sx;
      int py = y + sy;
      int pixel_index = (py * WIDTH + px) * 3;

      // set color for RGB channels
      BUFFER[pixel_index] = r;      // Red
      BUFFER[pixel_index + 1] = g;  // Green
      BUFFER[pixel_index + 2] = b;  // Blue
    }
  }
}

void draw_chess_board() {
  int board_size = (WIDTH < HEIGHT) ? WIDTH : HEIGHT;  // choose the smaller dimension
  int square_size = board_size / 8;                    // each square size
  int board_pixel_size = square_size * 8;              // total size of the chess board in pixels

  // calculate the starting position to center the board
  int start_x = (WIDTH - board_pixel_size) / 2;
  int start_y = (HEIGHT - board_pixel_size) / 2;

  // draw the chess board
  for (int y = 0; y < 8; y++) {
    for (int x = 0; x < 8; x++) {
      // determine color of the square (black or white)
      int color = ((x + y) % 2 == 0) ? CHESS_BOARD_WHITE : CHESS_BOARD_BLACK;

      // blit each square
      rect(start_x + x * square_size, start_y + y * square_size, square_size, square_size, color);
    }
  }
}

void graphics_init() {
  disp_init();

  rect(0, 0, WIDTH, HEIGHT, BACKGROUND);
  draw_chess_board();
  update(BUFFER, 0, 0, WIDTH, HEIGHT);
}