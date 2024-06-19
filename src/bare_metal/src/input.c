#include "input.h"

#include "delays.h"
#include "display.h"

int await_chess_input() {
  // while (!is_touching()) {
  //   wait_msec(1000);
  // }

  // wait_msec(10000);

  // if (!is_touching()) {
  //   return await_chess_input();
  // }

  coord_t touch = get_touch_pos();

  // Convert the touch position to a square
  int square_size = (WIDTH < HEIGHT) ? WIDTH / 8 : HEIGHT / 8;
  int x = touch.x / square_size;
  int y = touch.y / square_size;
  if (x < 0 || x >= 8 || y < 0 || y >= 8) {
    return await_chess_input();
  }

  return (7 - y) * 8 + x;
}