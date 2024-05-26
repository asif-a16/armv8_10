#include "imm_arithmetic.h"

#include <stdio.h>
#include "emulate.h"
#include "utils.h"

#define opc_mask 0x60000000
#define sh_mask 0x00400000
#define imm12_mask 0x003FFC00
#define rn_mask 0x000003E0
#define rd_mask 0x0000001F
#define sf_mask 0x10000000
#define w_mask 0x0000FFFF

// skipped optional SP cases
// magic numbers needs fixing

char imm_arithmetic(int instr, state_t *state) {
  int opc = select_bits(instr, 29, 30);
  int rn = select_bits(instr, 5, 9);
  int imm12 = select_bits(instr, 10, 21);
  int sh = select_bits(instr, 22, 22);
  int rd = select_bits(instr, 0, 4);
  int sf = select_bits(instr, 31, 31);
  long result;

  if (sh == 1) {  // shifting immediate flag
    imm12 <<= 12;
  }

  int carry = 0;
  long rnval = *select_reg(rn, state);
  // long oldres;
  if (opc >> 1 == 0) {  // add
    result = rnval + imm12;
    // oldres = result;
    if (sf == 0) {
      result &= thirty_two_bit_mask;
    }
    if (overflowed(*select_reg(rn, state), imm12, result, 1)) {
      carry = 1;
    }
  } else {  // sub
    result = rnval - imm12;
    // oldres = result;
    if (sf == 0) {
      result &= thirty_two_bit_mask;
    }
    if (rnval >= imm12) {
      carry = 1;
    }
  }

  // printf("%ld", oldres);

  if (opc & 0x1) {  // set flag command
    state->pstate = 0;
    if (result == 0x0) {
      state->pstate += ZRO;
    }
    // may destroy us in the future
    if (carry) {
      state->pstate += CAR;
      }
    if (extended_num(sf,result) < 0) {
      state->pstate += NEG;
    }
    if (overflowed(rnval, imm12, result, opc >> 1)) {
      state->pstate += OVF;
    }
  }

  if (sf == 0x0 && ((result & thirty_two_bit_mask) != result)) {
    return 1;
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
