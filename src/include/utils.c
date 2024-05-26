#include "utils.h"

// Inclusive
int select_bits(int input, char start, char end) {
  unsigned int mask = ((1U << (end - start + 1)) - 1) << start;
  return (input & mask) >> start;
}

int *select_register(int cond, state_t * state, )