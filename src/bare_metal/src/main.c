#include "delays.h"
#include "led.h"
#include "spi.h"
#include "display.h"

int main() {
  spi_init();
  disp_init();

  while (1) {
  }

  return 0;
}