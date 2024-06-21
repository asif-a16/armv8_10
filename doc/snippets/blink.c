volatile unsigned int *const GPIO_FSEL1 = (unsigned int *)0x3F200004;
volatile unsigned int *const GPIO_SET0 = (unsigned int *)0x3F20001C;
volatile unsigned int *const GPIO_CLR0 = (unsigned int *)0x3F200028;

void delay(volatile unsigned int count) {
  while (count--);
}

int main(void) {
  *GPIO_FSEL1 = (*GPIO_FSEL1 & ~(7 << 18)) | (1 << 18);

  while (1) {
    *GPIO_SET0 = (1 << 16);
    delay(500000);
    *GPIO_CLR0 = (1 << 16);
    delay(500000);
  }
  return 0;
}
