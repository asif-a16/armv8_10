#include "execute.h"

#include <stdio.h>

#include "branch.h"
#include "imm_arithmetic.h"
#include "reg_arithmetic.h"
#include "sdt.h"
#include "utils.h"

int fetch(state_t *state, char *mem) {
  return *((int *)(mem + state->pc));
}

char dec_exe_int(int instr, state_t *state, char *mem) {
  switch (select_bits(instr, 26, 28)) {
    case 4:
      switch (select_bits(instr, 23, 25)) {
        case 2:
          return imm_arithmetic(instr, state);
        case 5:
          return wide_move(instr, state);
        default:
          return 1;
      }
      break;
    case 5:
      int ret = branch(instr, state);
      state->pc -= 4;
      return ret;
    default:
      switch (select_bits(instr, 25, 27)) {
        case 5:
          if ((instr >> 28) & 1) {
            if (select_bits(instr, 21, 24) == 8) {
              return reg_multiply(instr, state);
            }
            return 1;
          } else {
            if ((instr >> 24) & 1) {
              if ((instr >> 21) & 1) {
                return 1;
              }
              return reg_arithmetic(instr, state);
            }
            return reg_logical(instr, state);
          }
        case 4:
        case 6:
          return sdt(instr, state, mem);
      }
  }
  return 1;
}

char dec_exe(int instr, state_t *state, char *mem) {
  if (instr == HALT_INSTR) return 1;
  char ret = dec_exe_int(instr, state, mem);
  state->pc += 4;
  state->zero = 0;
  if (ret) {
    fprintf(stderr, "CRASHED! With instr: %x\n", instr);
  }
  return ret;
}

state_t execute(char *mem) {
  state_t state = {.pstate = 0x4};  // Zero flag is set initially
  while (!dec_exe(fetch(&state, mem), &state, mem)) {
  }
  return state;
}