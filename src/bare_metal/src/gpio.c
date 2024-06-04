#include "gpio.h"

#include "delays.h"

void set_pin_function(unsigned int pin, unsigned int function) {
  volatile unsigned int* fsel = GPFSEL0 + (pin / 10);
  unsigned int shift = (pin % 10) * 3;
  *fsel = (*fsel & ~(7 << shift)) | (function << shift);
}

void set_gpio(unsigned int pin, unsigned int value) {
  if (value)
    *GPSET0 = 1 << pin;
  else
    *GPCLR0 = 1 << pin;
}

int get_gpio(unsigned int pin) {
  return (*GPLEV0 >> pin) & 1;
}

void gpio_pin_enable(int pin) {
  *GPPUD = 0;
  wait_msec(150);
  GPPUDCLK0[pin / 32] = 1 << (pin % 32);
  wait_msec(150);
  *GPPUD = 0;
  GPPUDCLK0[pin / 32] = 0;
}