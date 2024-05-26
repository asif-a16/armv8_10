#include "utils.h"

#include "../emulate.h"

// Inclusive
int select_bits(int input, char start, char end) {
  unsigned int mask = ((1U << (end - start + 1)) - 1) << start;
  return (input & mask) >> start;
}

long select_bits_long(long input, char start, char end) {
  unsigned long mask = ((1UL << (end - start + 1)) - 1) << start;
  return (input & mask) >> start;
}

long *select_reg(int reg, state_t *state) {
  return reg ^ ZERO_REG ? &state->reg[reg] : &state->zero;
}

long extended_num(int sf, long number) {
  return sf ? number : (int)number;
}

long sign_extend(int simm, int n) {
  if (simm & (1 << (n - 1))) {
    simm |= ~((1 << n) - 1);
  } else {
    simm &= (1 << n) - 1;
  }

  return (long)simm;
}

int find_sign(int sf, long value) {
  return (sf ? value : (int)value) < 0;
}