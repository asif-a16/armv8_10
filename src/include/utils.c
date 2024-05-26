#include "utils.h"
#include "../emulate.h"

#define thirty_two_bit_mask 0x00000000FFFFFFFF

// Inclusive
int select_bits(int input, char start, char end) {
  unsigned int mask = ((1U << (end - start + 1)) - 1) << start;
  return (input & mask) >> start;
}

long *select_reg(int reg, state_t * state) {
  return reg ^ ZERO_REG ? &state->reg[reg] : &state->zero;
}

long extended_num(int sf, long number) {
  return sf ? number : (int) number;
}

char overflowed(long num, long num2, long result) { // return 1 if overflow, otherwise 0
  if (num >= 0 && num2 >= 0 && result < 0) {
    return 1;
  }
  if (num < 0 && num2 < 0 && result >= 0) {
    return 1;
  }
  return 0;
}

char overflowed(long num, long num2, long result) { // return 1 if overflow, otherwise 0
  if (num >= 0 && num2 >= 0 && result < 0) {
    return 1;
  }
  if (num < 0 && num2 < 0 && result >= 0) {
    return 1;
  }
  return 0;
}