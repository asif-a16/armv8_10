#include <stdint.h>

int main(void) {
  uint32_t w0 = 0x40;
  uint32_t w1 = 0x4;
  uint64_t x2 = 0x3f20 << 16;
  *(uint32_t*)x2 = w0;

repeat:
  *(uint32_t*)(x2 + 28) = w1;

  uint64_t x30 = 0x40 << 16;
delay_loop_one:
  x30--;
  if (x30 != 0) goto delay_loop_one;

  *(uint32_t*)(x2 + 40) = w1;

  x30 = 0x40 << 16;
delay_loop_two:
  x30--;
  if (x30 != 0) goto delay_loop_two;

  goto repeat;

  return 0;
}
