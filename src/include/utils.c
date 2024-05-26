#include "utils.h"

#include "../emulate.h"

// Inclusive
int select_bits(int input, char start, char end) {
  unsigned int mask = ((1U << (end - start + 1)) - 1) << start;
  return (input & mask) >> start;
}

long select_bits_long(long input, char start, char end) {
  unsigned long mask = ((1U << (end - start + 1)) - 1) << start;
  return (input & mask) >> start;
}

long *select_reg(int reg, state_t *state) {
  return reg ^ ZERO_REG ? &state->reg[reg] : &state->zero;
}

long extended_num(int sf, long number) {
  return sf ? number : (int)number;
}

char overflowed(long num, long num2, long result, char sub) {  // return 1 if overflow, otherwise 0
  if (!sub) num2 *= -1;
  if (num >= 0 && num2 >= 0 && result < 0) {
    return 1;
  }
  if (num < 0 && num2 < 0 && result >= 0) {
    return 1;
  }
  return 0;
}

long simm(int x, int n) {
    unsigned long mask = (1U << n) - 1;
    unsigned long value = x & mask;

    if (value & (1U << (n - 1))) {
        value |= ~mask;
    }

    return (long)value;
}