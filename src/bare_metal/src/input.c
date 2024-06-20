#include "input.h"

#include "delays.h"
#include "display.h"

coord_t await_chess_input() {
  // while (!is_touching()) {
  //   wait_msec(1000);
  // }

  // wait_msec(10000);

  // if (!is_touching()) {
  //   return await_chess_input();
  // }

  coord_t touch = get_touch_pos();

  return touch;
}