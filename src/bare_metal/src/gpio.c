#include "gpio.h"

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