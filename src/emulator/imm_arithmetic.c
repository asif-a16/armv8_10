#include "imm_arithmetic.h"

#include <stdio.h>

#include "emulate.h"
#include "utils.h"

// skipped optional SP cases
// magic numbers needs fixing

char imm_arithmetic(int instr, state_t *state) {
  int opc = select_bits(instr, opc_start, opc_end);
  int rn = select_bits(instr, rn_start, rn_end);
  long imm12 = select_bits(instr, imm12_start, imm12_end);
  int sh = select_bits(instr, sh_start, sh_end);
  int rd = select_bits(instr, rd_start, rd_end);
  int sf = select_bits(instr, dp_sf_start, dp_sf_end);
  long result;

  if (sh == 1) {  // shifting immediate flag
    imm12 <<= dpi_imm_sh_shift;
  }

  long rnval = *select_reg(rn, state); 
  result = rnval + (opc >> 1 ? -imm12 : imm12);//read spec for why?

  if (sf == 0) { //32 bit mode
    result = (int)result;
  }

  if (opc & 0x1) {  // set flag command
    state->pstate = 0;
    state->pstate += ZRO * (result == 0);
    state->pstate += NEG * find_sign(sf, result);

    //flag settings, kinda copmlicated? works, probably cant be simplified? try anyway tho.
    if (opc >> 1) {
      // Sub
      state->pstate += CAR * ((unsigned long)rnval >= (unsigned long)imm12);
      state->pstate += OVF * ((!find_sign(sf, rnval) && find_sign(sf, imm12) && find_sign(sf, result)) || (find_sign(sf, rnval) && !find_sign(sf, imm12) && !find_sign(sf, result)));
    } else {
      // Add
      state->pstate += CAR * ((unsigned long)result < (unsigned long)rnval);
      state->pstate += OVF * ((!find_sign(sf, rnval) && !find_sign(sf, imm12) && find_sign(sf, result)) || (find_sign(sf, rnval) && find_sign(sf, imm12) && !find_sign(sf, result)));
    }
  }

  if (sf == 0) { //masking
    result &= thirty_two_bit_mask;
  }

  *select_reg(rd, state) = result; //placing result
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
      shift = dp_wide_hw_shift;
      imm16 <<= shift;
    }
  }

  switch (opc) { //read spec for why
    case 0:
      *select_reg(rd, state) = ~imm16; //NOT mask
      break;
    case 2:
      *select_reg(rd, state) = imm16;
      break;
    case 3:
      long first_part = select_bits_long(*select_reg(rd, state), hw * 16 + 16, 63) << (hw * 16 + 16);  // sign may cause problem?
      long second_part = select_bits_long(*select_reg(rd, state), 0, hw * 16 - 1);
      *select_reg(rd, state) = first_part + imm16 + second_part;
      break;
  }

  if (sf == 0x0) { //32 bit mode
    *select_reg(rd, state) &= thirty_two_bit_mask;
  }
  return 0;
}
