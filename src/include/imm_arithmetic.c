#include "imm_arithmetic.h"

#include <stdio.h>

#include "emulate.h"
#include "utils.h"

// skipped optional SP cases
// magic numbers needs fixing

char imm_arithmetic(int instr, state_t *state) {
  int opc = select_bits(instr, 29, 30);
  int rn = select_bits(instr, 5, 9);
  long imm12 = select_bits(instr, 10, 21);
  int sh = select_bits(instr, 22, 22);
  int rd = select_bits(instr, 0, 4);
  int sf = select_bits(instr, 31, 31);
  long result;

  if (sh == 1) {  // shifting immediate flag
    imm12 <<= 12;
  }

  long rnval = *select_reg(rn, state);
  result = rnval + (opc >> 1 ? -imm12 : imm12);
  if (sf == 0) {
    result = (int) result;
  }

  if (opc & 0x1) {  // set flag command
    state->pstate = 0;
    state->pstate += ZRO * (result == 0);
    state->pstate += NEG * (result < 0);
    if (opc >> 1) {
      // Sub
      state->pstate += CAR * (rnval >= imm12);
      state->pstate += OVF * ((rnval > 0 && imm12 < 0 && result < 0) || (rnval < 0 && imm12 > 0 && result > 0));
    } else {
      // Add
      state->pstate += CAR * ((unsigned long)result < (unsigned long)rnval);
      state->pstate += OVF * ((rnval > 0 && imm12 > 0 && result < 0) || (rnval < 0 && imm12 < 0 && result > 0));
    }
  }

  if (sf == 0) {
    result &= thirty_two_bit_mask;
  }

  *select_reg(rd, state) = result;
  return 0;
}

char wide_move(int instr, state_t *state) {
  int opc = select_bits(instr, 29, 30);
  int hw = select_bits(instr, 21, 22);
  long imm16 = select_bits(instr, 5, 20);
  int rd = select_bits(instr, 0, 4);
  int sf = select_bits(instr, 31, 31);
  int shift;

  if (sf == 0x1) {
    shift = hw * 16;
    imm16 <<= shift;
  } else {
    if (hw == 0x1) {
      shift = 16;
      imm16 <<= shift;
    }
  }
      //  printf("imm16: %lx\n",imm16);
  // printf("sf is: %d\n", sf);
  // printf("the value of hw is: %d\n",hw);
  // printf("current value of state->reg[rd]: %ld\n",state->reg[rd]);
  // printf("current value of imm16: %d\n",imm16);
  // printf("opc is: %d\n", opc);
  switch (opc) {
    case 0:
      *select_reg(rd, state) = ~imm16;
      break;
    case 2:
      *select_reg(rd, state) = imm16;
      break;
    case 3:
      long first_part = select_bits( *select_reg(rd, state), hw * 16 + 16, 63) << (hw * 16 + 16);  // sign may cause problem?
      long second_part = select_bits( *select_reg(rd, state), 0, hw * 16 - 1);
      //  printf("second part: %lx\n",second_part);
       *select_reg(rd, state) = first_part + imm16 + second_part;
      break;
    break;
  }

  if (sf == 0x0) {
     *select_reg(rd, state) &= thirty_two_bit_mask;
  }
  return 0;
}
