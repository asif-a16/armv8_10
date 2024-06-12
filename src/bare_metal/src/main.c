#include "delays.h"
#include "graphics.h"
#include "led.h"
#include "spi.h"
#include "uart.h"

int main() {
  spi_init();
  graphics_init();

  while (1) {
  }

  return 0;
}