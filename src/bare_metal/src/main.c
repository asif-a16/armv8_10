#include <stdlib.h>

volatile unsigned int *const GPIO_FSEL1 = (unsigned int *)0x3F200004;
volatile unsigned int *const GPIO_SET0 = (unsigned int *)0x3F20001C;
volatile unsigned int *const GPIO_CLR0 = (unsigned int *)0x3F200028;

void delay(volatile unsigned int count) {
  while (count--) {
  }
}

int main(void) {
  // Write hello world to a file

  // Configure the LED pin as an output (GPIO 16 on the Raspberry Pi)
  *GPIO_FSEL1 = (*GPIO_FSEL1 & ~(7 << 18)) | (1 << 18);
  *GPIO_SET0 = (1 << 16);

  // int arr[10];
  int *arr = (int *)malloc(10 * sizeof(int));

  arr[0] = 0;
  arr[1] = 1;
  arr[2] = 0;
  arr[3] = 1;
  arr[4] = 0;
  arr[5] = 0;
  arr[6] = 0;
  arr[7] = 1;
  arr[8] = 1;
  arr[9] = 1;

  int index = 0;
  while (1) {
    if (arr[index]) {
      *GPIO_SET0 = (1 << 16);
    } else {
      *GPIO_CLR0 = (1 << 16);
    }

    delay(500000);

    index++;
    if (index == 10) {
      index = 0;
    }
  }
  return 0;
}