#include <stdlib.h>

#include "delays.h"
#include "display.h"
#include "lfb.h"
#include "uart.h"

int main(void) {

  uart_init();

  disp_init();

  // write_instr(0x01);


  write_instr(0x21);

  while (1) {
  }
  return 0;
}