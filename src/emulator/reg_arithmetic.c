#include "reg_arithmetic.h"
#include <stdio.h>
#include "emulate.h"
#include "utils.h"

/// data processing instr (register)

long lsl(int sf, long value, int num) { //logical shift left
  value <<= num;
  return sf ? value : (int)value;
}

long lsr(int sf, long value, int num) { //losical shift right
  return sf ? (unsigned long)value >> num : (unsigned int)value >> num;
}

long asr(int sf, long value, int num) { //arithmetic shift right
  return (sf ? value : (int)value) >> num;
}

long ror(int sf, long value, int num) { //rotate right
  int width = sf ? _64_bit_reg_size : _32_bit_reg_size; //different mode depending on 32/64 bit mode
  int shift = num % width;
  if (shift <= 0) {//no change if shift 0 or negative
    return value;
  }
  long left = select_bits_long(value, 0, shift - 1) << (width - shift);
  long right = select_bits_long(value, shift, width - 1);
  return left | right; //combines the bits via OR mask
}

long al_shift(int instr, state_t *state) {  //arithmetic shift operations
  // does not include bitwise negated in logical
  //seperating the binary number into its parts
  int sf = select_bits(instr, sf_start, sf_end);
  int al = select_bits(instr, al_start, al_end);
  int shift = select_bits(instr, shift_start, shift_end);
  int rm = select_bits(instr, rm_start, rm_end);
  int operand = select_bits(instr, operand_start, operand_end);
  long result = 0;
  if (rm != 0x1F) {
    switch (shift) { //chooses which shift to act on, view spec
      case 0:
        result = lsl(sf, *select_reg(rm, state), operand);
        break;
      case 1:
        result = lsr(sf, *select_reg(rm, state), operand);
        break;
      case 2:
        result = asr(sf, *select_reg(rm, state), operand);
        break;
      case 3:
        if (al == 0) { //view spec, rotate only happens when al is 0
          result = ror(sf, *select_reg(rm, state), operand);
          break;
        }
    }
  }

  return result;
}

char reg_arithmetic(int instr, state_t *state) { //DPI register
  int sf = select_bits(instr, sf_start, sf_end);
  int opc = select_bits(instr, opc_start, opc_end);
  int rn = select_bits(instr, rn_start, rn_end);
  int rd = select_bits(instr, rd_start, rd_end);
  long shifted = 0;

  shifted = al_shift(instr, state);  // retruns the shifted value from register (value in register remains unchanged)
  long rnval = *select_reg(rn, state); //selecting result register
  long result = rnval + (opc >> 1 ? -shifted : shifted); 

  // debugg purpose
  // printf("%ld\n", rnval);
  // printf("%ld\n", shifted);
  // printf("%ld\n", result);

  if (sf == 0) { //32 bit masking
    result = (int)result;
  }

  if (opc & 0x1) {  // set flag command
    state->pstate = 0;
    state->pstate += ZRO * (result == 0);
    state->pstate += NEG * find_sign(sf, result);
    if (opc >> 1) { //setting the flags
      // Sub
      state->pstate += CAR * ((unsigned long)rnval >= (unsigned long)shifted);
      state->pstate += OVF * ((!find_sign(sf, rnval) && find_sign(sf, shifted) && find_sign(sf, result)) || (find_sign(sf, rnval) && !find_sign(sf, shifted) && !find_sign(sf, result)));
    } else {
      // Add
      state->pstate += CAR * ((unsigned long)result < (unsigned long)rnval);
      state->pstate += OVF * ((!find_sign(sf, rnval) && !find_sign(sf, shifted) && find_sign(sf, result)) || (find_sign(sf, rnval) && find_sign(sf, shifted) && !find_sign(sf, result)));
    }
  }

  if (sf == 0) { //32 bit mode masking
    result &= thirty_two_bit_mask;
  }

  *select_reg(rd, state) = result; //updating result
  return 0; //no errors return 0
}

char reg_logical(int instr, state_t *state) {  // need to include the fact that 11111 encodes zero register
  int opc = select_bits(instr, opc_start, opc_end);
  int n = select_bits(instr, n_start, n_end);
  int rn = select_bits(instr, rn_start, rn_end);
  int rd = select_bits(instr, rd_start, rd_end);
  char sf = select_bits(instr, sf_start, sf_end);
  // al_shift should be able to just be called in the wswitch (optional?)
  long shifted = al_shift(instr, state);  // retruns the shifted value from register (value in register remains unchanged)
  if (n) { //view spec, if n = 1, NOT the shifted
    shifted = ~shifted;
  }

  long res;

  switch (opc) { //chooses correct masking, view spec
    case 1:
      res = *select_reg(rn, state) | shifted; //OR
      break;
    case 2:
      res = *select_reg(rn, state) ^ shifted; //XOR
      break;
    default:  // cases 0 and 3 (same mask)
      res = *select_reg(rn, state) & shifted; //AND
      break;
  }

  if (sf == 0) { //32 bit mode masking
    res = (int)res;
  }

  if (opc == 3) { // update condition flags
    state->pstate = 0;
    state->pstate += NEG * find_sign(sf, res);
    state->pstate += ZRO * (res == 0);
  }

  if (sf == 0) { //32 bit mode masking
    res &= thirty_two_bit_mask;
  }

  *select_reg(rd, state) = res; //update result reg
  return 0; //no errors, return 0
}

char reg_multiply(int instr, state_t *state) { //DPI register multiplication
  char sf = select_bits(instr, sf_start, sf_end);
  int x = select_bits(instr, x_start, x_end);
  int rm = select_bits(instr, rm_start, rm_end);
  int ra = select_bits(instr, ra_start, ra_end);
  int rn = select_bits(instr, rn_start, rn_end);
  int rd = select_bits(instr, rd_start, rd_end);

  long value = *select_reg(rn, state) * *select_reg(rm, state);
  if (sf == 0) { //32-bit mode masking
    value &= thirty_two_bit_mask;
  }

  if (x == 1) { //view spec
    *select_reg(rd, state) = *select_reg(ra, state) - value;
  } else {
    *select_reg(rd, state) = *select_reg(ra, state) + value;
  }

  if (sf == 0) { //32 bit mode
    *select_reg(rd, state) &= thirty_two_bit_mask;
  }
  return 0; //no errors, return 0
}
