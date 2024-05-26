#include "branch.h"
#include "emulate.h"
#include "utils.h"
#include <stdio.h>

char matches_condition(int instr, state_t *state) {
  switch (select_bits(instr, 1, 3)) {
    case 0:
      return state->pstate & ZRO;
    case 5:
      return (state->pstate & NEG) == (state->pstate & OVF);
    case 6:
      return (state->pstate & NEG) == (state->pstate & OVF) && (state->pstate & ZRO) == 0;
    default:
      return 1;
  }
}

char branch(int instr, state_t *state) {

  printf("BRANCH WITH PSTATE: %x", state->pstate);

  switch (select_bits(instr, 30, 31)) {
    case 0:  // Unconditional
      state->pc += select_bits(instr, 0, 25) * 4;
      return 0;
    case 1:  // Conditional
      if ((matches_condition(instr, state) > 0) ^ (instr % 2)) {
        state->pc += select_bits(instr, 5, 23) * 4;
      } else {
        state->pc += 4;
      }
      return 0;
    case 3:  // Register
      state->pc = *select_reg(select_bits(instr, 5, 9), state);
      return 0;
  }
  return 1;
}