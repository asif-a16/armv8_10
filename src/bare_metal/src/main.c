#include <stdlib.h>

#include "delays.h"
#include "display.h"
#include "gpio.h"

int main(void) {
  set_pin_function(21, 1);
  set_gpio(21, 1);
  wait_msec(1000000);
  set_gpio(21, 0);

  disp_init();

  wait_msec(1000000);

  set_pin_function(21, 1);
  set_gpio(21, 1);
  wait_msec(1000000);
  set_gpio(21, 0);


  write_instr(0x11);

  wait_msec(1000000);

  set_pin_function(21, 1);
  set_gpio(21, 1);
  wait_msec(1000000);
  set_gpio(21, 0);

  while (1) {
  }
  return 0;
}