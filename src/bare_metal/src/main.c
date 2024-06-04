#include "delays.h"
#include "led.h"
#include "spi.h"

int main() {
  spi_init();
  led_display_init();
  wait_msec(2000);
  led_display_clear();
  wait_msec(2000);
  led_display_send_command(LD_DIGIT4, 0b00110111);
  led_display_send_command(LD_DIGIT3, 0b01001111);
  led_display_send_command(LD_DIGIT2, 0b00001110);
  led_display_send_command(LD_DIGIT1, 0b00001110);
  led_display_send_command(LD_DIGIT0, 0b01111110);

  while (1) {
  }

  return 0;
}