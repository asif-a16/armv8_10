#include "delays.h"
#include "led.h"
#include "spi.h"
#include "graphics.h"

int main() {
  spi_init();
  graphics_init();

  while (1) {
  }

  return 0;
}