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
  int width = sf ? 64 : 32; //different mode depending on 32/64 bit mode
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
  int sf = select_bits(instr, 31, 31);
  int al = select_bits(instr, 24, 24);
  int shift = select_bits(instr, 22, 23);
  int rm = select_bits(instr, 16, 20);
  int operand = select_bits(instr, 10, 15);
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
  int sf = select_bits(instr, 31, 31);
  int opc = select_bits(instr, 29, 30);
  int rn = select_bits(instr, 5, 9);
  int rd = select_bits(instr, 0, 4);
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
  int opc = select_bits(instr, 29, 30);
  int n = select_bits(instr, 21, 21);
  int rn = select_bits(instr, 5, 9);
  int rd = select_bits(instr, 0, 4);
  char sf = select_bits(instr, 31, 31);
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
  char sf = select_bits(instr, 31, 31);
  int x = select_bits(instr, 15, 15);
  int rm = select_bits(instr, 16, 20);
  int ra = select_bits(instr, 10, 14);
  int rn = select_bits(instr, 5, 9);
  int rd = select_bits(instr, 0, 4);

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
