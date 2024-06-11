#include "execute.h"

#include <stdio.h>

#include "branch.h"
#include "imm_arithmetic.h"
#include "reg_arithmetic.h"
#include "sdt.h"
#include "utils.h"

int fetch(state_t *state, char *mem) { //getting instruction from memory aka, fetching
  return *((int *)(mem + state->pc));
}

char dec_exe_int(int instr, state_t *state, char *mem) { // decode execute stage (choose correct operation)
  int op0 = select_bits(instr, op0_start, op0_end);
  switch (op0) { //matches correct operations
    case 4:
      int opi = select_bits(instr, opi_start, opi_end);
      switch (opi) {
        case 2:
          return imm_arithmetic(instr, state);
        case 5:
          return wide_move(instr, state);
        default:
          return 1; //error returns 1, no matches
      }
      break;
    case 5:
      int ret = branch(instr, state);
      state->pc -= clock_skip; //revert clock when branching
      return ret;
    default:
      int op0two = select_bits(instr, op0two_start, op0two_end); //uses last 3 bits of OP0 to further select bits
      switch (op0two) {
        case 5:
          if ((instr >> 28) & 1) {
            if (select_bits(instr, 21, 24) == 8) {
              return reg_multiply(instr, state);
            }
            return 1; //no matches, return 1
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

char dec_exe(int instr, state_t *state, char *mem) {//decode and execute
  if (instr == HALT_INSTR) return 1;//HLT, so stop
  char ret = dec_exe_int(instr, state, mem);//choose operation
  state->pc += clock_skip;//update clock
  state->zero = 0;
  if (ret) {
    fprintf(stderr, "CRASHED! With instr: %x\n", instr); //error if not HLT but returns 1
  }
  return ret;
}

state_t execute(char *mem) {
  state_t state = {.pstate = 0x4};  // Zero flag is set initially
  while (!dec_exe(fetch(&state, mem), &state, mem)) {}
  return state;
}