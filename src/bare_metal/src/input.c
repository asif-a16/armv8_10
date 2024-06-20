#include "input.h"

#include "delays.h"
#include "display.h"
#include "graphics.h"

int await_chess_input() {
  while (is_touching());
  while (!is_touching()) {
    graphics_update(0, 0, 100, 50);
  }

  coord_t touch = get_touch_pos();

  wait_cycles(1000);

  if (touch.x > HEIGHT || touch.y > HEIGHT) {
    return -1;
  }

  int square_size = (WIDTH < HEIGHT) ? WIDTH / 8 : HEIGHT / 8;
  int x = touch.x / square_size;
  int y = touch.y / square_size;
  if (x < 0 || x >= 8 || y < 0 || y >= 8) {
    return -1;
  }

  return (7 - y) * 8 + x;
}
