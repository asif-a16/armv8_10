#include <stdlib.h>

#include "delays.h"
#include "gpio.h"
#include "lfb.h"
#include "uart.h"

int main(void) {
  // // set up serial console
  uart_init();

  lfb_t lfb = lfb_init();

  // display a pixmap
  int arr[10];

  arr[0] = 0xFF0000;
  arr[1] = 0x00FF00;
  arr[2] = 0x0000FF;
  arr[3] = 0xFFFF00;
  arr[4] = 0xFF00FF;
  arr[5] = 0x00FFFF;
  arr[6] = 0xFFFFFF;
  arr[7] = 0x000000;
  arr[8] = 0x0000FF;
  arr[9] = 0x00FF00;

  int index = 0;
  while (1) {
    lfb_showpicture(&lfb, arr[index]);

    wait_msec(1000000);

    index++;
    if (index == 10) {
      index = 0;
    }
  }
  return 0;
}