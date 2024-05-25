#include "branch.h"
#include <stdio.h>
#include "emulate.h"
#include "utils.h"

char matches_condition(int instr, state_t *state) {
  switch(select_bits(instr, 1, 3, 0)) {
    case 0: return state->pstate & ZRO;
    case 5: return state->pstate & NEG == state->pstate & OVF;
    case 6: return state->pstate & NEG == state->pstate & OVF && state->pstate & ZRO == 0;
    case 7: return 1;
  }
}

void branch(int instr, state_t *state, char *mem) {
    switch(select_bits(instr, 30, 31, 0)) {
      case 0: // Unconditional
        state->pc += select_bits(instr, 0, 25, 0) * 4 - 4;
        break;
      case 1: // Conditional
        if(matches_condition(instr, state) ^ (instr & 1)) {
          state->pc += select_bits(instr, 5, 23, 0) * 4 - 4;
        }
        break;
      case 3: // Register
        state->pc = state->reg[select_bits(instr, 5, 9, 0)] - 4;
        break;
      default:
        fprintf(stderr, "Unrecognised instruction: %x\n", instr);
    }
}