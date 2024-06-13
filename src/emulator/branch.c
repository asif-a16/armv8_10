#include "branch.h"
#include "emulate.h"
#include "utils.h"

char matches_condition(int instr, state_t *state) {
  int cond = select_bits(instr, cond_start, cond_end);
  switch (cond) { //selects correct conditions, view spec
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
  int br = select_bits(instr, br_start, br_end);
  switch (br) {
    case 0:  // Unconditional
      int simm26 = select_bits(instr, simm26_start, simm26_end);
      state->pc += sign_extend(simm26, 26) * clock_skip;
      return 0;
    case 1:  // Conditional
      int simm19 = select_bits(instr, simm19_start, simm19_end);
      if ((matches_condition(instr, state) > 0) ^ (instr % 2)) {
        state->pc += sign_extend(simm19, 19) * clock_skip;
      } else {
        state->pc += 4;
      }
      return 0;
    case 3:  // Register

      if (select_bits(instr, 0, 4)) {
        // nop
        state->pc += clock_skip;
        return 0;
      }
      int xn = select_bits(instr, xn_start, xn_end);
      state->pc = *select_reg(xn, state);
      return 0;
  }
  return 1;
}