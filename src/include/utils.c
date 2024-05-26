#include "utils.h"
#include "../emulate.h"

// Inclusive
int select_bits(int input, char start, char end) {
  unsigned int mask = ((1U << (end - start + 1)) - 1) << start;
  return (input & mask) >> start;
}

long *select_reg(int reg, state_t * state) {
  if (reg == ZERO_REG) {
    return &state->zero;
  }
  return &state->reg[reg];
}
