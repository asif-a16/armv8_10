#include "input.h"

#include "delays.h"
#include "display.h"
#include "graphics.h"

int await_chess_input() {
  while (is_touching());
  while (!is_touching()) {
    // We need to update the screen here, for some reason
    graphics_update(0, 0, 100, 50);
  }

  coord_t touch = get_touch_pos();

  wait_cycles(1000);

  if (touch.x > HEIGHT || touch.y > HEIGHT) {
    return -1;
  }

  int x = touch.x / SQUARE_SIZE;
  int y = touch.y / SQUARE_SIZE;
  if (x < 0 || x >= 8 || y < 0 || y >= 8) {
    return -1;
  }

  return (7 - y) * 8 + x;
}
