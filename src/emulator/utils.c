#include "utils.h"

#include "../emulate.h"

// Inclusive
int select_bits(int input, char start, char end) { //selects a specific slice of bits from a string of it
  unsigned int mask = ((1U << (end - start + 1)) - 1) << start;
  return (input & mask) >> start;
}

long select_bits_long(long input, char start, char end) { //the same as select_bits() but can be used on long
  unsigned long mask = ((1UL << (end - start + 1)) - 1) << start;
  return (input & mask) >> start;
}

long *select_reg(int reg, state_t *state) { //chooses wanted register
  return reg ^ ZERO_REG ? &state->reg[reg] : &state->zero;
}

long extended_num(int sf, long number) { //extends number into long
  return sf ? number : (int)number;
}

long sign_extend(int simm, int n) { //extends number with sign in mind
  if (simm & (1 << (n - 1))) {      // used when switching from 32 bits to 64 bitss
    simm |= ~((1 << n) - 1);
  } else {
    simm &= (1 << n) - 1;
  }
  return (long)simm;
}

int find_sign(int sf, long value) { //finds the sign of the number
  return (sf ? value : (int)value) < 0;
}