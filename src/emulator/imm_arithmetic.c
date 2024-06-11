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

  long rnval = *select_reg(rn, state); // gets correct register to place results in
  result = rnval + (opc >> 1 ? -imm12 : imm12); //selects correct option

  if (sf == 0) {
    result = (int)result; //32 bit masking
  }

  if (opc & 0x1) {  // set flag command
    state->pstate = 0;
    state->pstate += ZRO * (result == 0);
    state->pstate += NEG * find_sign(sf, result);
    if (opc >> 1) { //setting the flags
      // Sub
      state->pstate += CAR * ((unsigned long)rnval >= (unsigned long)imm12);
      state->pstate += OVF * ((!find_sign(sf, rnval) && find_sign(sf, imm12) && find_sign(sf, result)) || (find_sign(sf, rnval) && !find_sign(sf, imm12) && !find_sign(sf, result)));
    } else {
      // Add
      state->pstate += CAR * ((unsigned long)result < (unsigned long)rnval);
      state->pstate += OVF * ((!find_sign(sf, rnval) && !find_sign(sf, imm12) && find_sign(sf, result)) || (find_sign(sf, rnval) && find_sign(sf, imm12) && !find_sign(sf, result)));
    }
  }

  if (sf == 0) { // 32 bit mode, masking
    result &= thirty_two_bit_mask;
  }

  *select_reg(rd, state) = result; //puts results in register
  return 0; //no errors, return 0
}

char wide_move(int instr, state_t *state) { //wide moves operation
  int opc = select_bits(instr, opc_start, opc_end);
  int hw = select_bits(instr, hw_start, hw_end);
  long imm16 = select_bits(instr, imm16_start, imm16_end);
  int rd = select_bits(instr, rd_start, rd_end);
  int sf = select_bits(instr, dp_sf_start, dp_sf_end);
  int shift;

  if (sf == 0x1) { //view spec
    shift = hw * dp_wide_hw_shift;
    imm16 <<= shift;
  } else {
    if (hw == 0x1) { //view spec
      shift = dp_wide_hw_shift;
      imm16 <<= shift;
    }
  }

  switch (opc) { //chooses mode, ivew spec
    case 0:
      *select_reg(rd, state) = ~imm16; //NOT immediate value
      break;
    case 2:
      *select_reg(rd, state) = imm16; //use immediate value
      break;
    case 3:
      long first_part = select_bits_long(*select_reg(rd, state), hw * dp_wide_hw_shift + dp_wide_hw_shift, _64_bit_reg_size-1) << (hw * dp_wide_hw_shift + dp_wide_hw_shift);  // sign may cause problem?
      long second_part = select_bits_long(*select_reg(rd, state), 0, hw * dp_wide_hw_shift - 1);
      *select_reg(rd, state) = first_part + imm16 + second_part; //switches 2 slices of the binary string around.
      break;
  }

  if (sf == 0x0) {
    *select_reg(rd, state) &= thirty_two_bit_mask; // 32 bit mode, masking
  }
  return 0;//no errors, return 0
}
