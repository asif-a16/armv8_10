#include <stdlib.h>

#include "delays.h"
#include "display.h"
#include "lfb.h"
#include "uart.h"

int main(void) {

  uart_init();

  disp_init();

  wait_msec(1000000);

  write_instr(0x01);

  wait_msec(100000);

  write_instr(0x28);

  while (1) {
  }
  return 0;
}