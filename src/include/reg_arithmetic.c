#include "reg_arithmetic.h"


#include "emulate.h"
#include "utils.h"
#include <stdio.h>

/// data processing instr (register)

int find_sign(int sf, long value) {
  long sign;
  if (sf == 0) {
    sign = select_bits(value, 31, 31);
  } else {
    sign = select_bits(value, 63, 63);
  }
  return sign;
}

long lsl(int sf, long value, int num) {
  value <<= num;
  if (sf == 0x0) {
    value &= thirty_two_bit_mask;
  }
  return value;
}

long lsr(int sf, long value, int num) {
  long result = ((unsigned long)value) >> num;
  if (sf == 0x0) {  // may not be necessayr to do this? as value already 32 bits(check)
    result &= thirty_two_bit_mask;
  }
  return result;
}

long asr(int sf, long value, int num) {
  if (sf == 1) {
    return (value >> num);
  }
  int result = value & thirty_two_bit_mask;
  int number = result;
  number >>= num;

  if (sf == 0x0) {  // may not be necessary to do this?
    result &= thirty_two_bit_mask;
  }
  return result;
}

long ror(int sf, long value, int num) {
  int width;
  if (sf == 1) {
    width = 64;
  } else {
    width = 32;
  }
  int shift = num % width;
  if (shift <= 0) { // this does not check neg values
    return value;
  }
          // printf("rm is: %lx\n", value);
  // printf("rm is: %x\n", select_bits(value, 0, width-1));
  long left = select_bits_long(value, 0, shift-1) << (width - shift);
  long right = select_bits_long(value, shift, width - 1);
  // printf("print rotated: %lx\n",left + right);
  return left + right;
}

long al_shift(int instr, state_t *state) {  // does not include bitwise negated in logical
  int sf = select_bits(instr, 31, 31);  
  int al = select_bits(instr, 24, 24);
  int shift = select_bits(instr, 22, 23);
  int rm = select_bits(instr, 16, 20);
  int operand = select_bits(instr, 10, 15);
  long result = 0;
  if (rm != 0x1F) {
    switch (shift) {
      case 0:
        result = lsl(sf, state->reg[rm], operand);
        break;
      case 1:
        result = lsr(sf, state->reg[rm], operand);
        break;
      case 2:
        result = asr(sf, state->reg[rm], operand);
        break;
      case 3:
        if (al == 0) {
          result = ror(sf, state->reg[rm], operand);
          break;
        }
      default:
        return 1;
    }
  }
  return result;
}

char reg_arithmetic(int instr, state_t *state) {
  int sf = select_bits(instr, 31, 31);
  int opc = select_bits(instr, 29, 30);
  int rn = select_bits(instr, 5, 9);
  int rd = select_bits(instr, 0, 4);
  long shifted = 0;

  shifted = al_shift(instr, state); //retruns the shifted value from register (value in register remains unchanged)
  long rnval = *select_reg(rn, state);
  long result = rnval + (opc >> 1 ? -shifted : shifted);

  if (sf == 0) {
    result = (int) result;
  }

  if (opc & 0x1) {  // set flag command
    state->pstate = 0;
    state->pstate += ZRO * (result == 0);
    state->pstate += NEG * (result < 0);
    if (opc >> 1) {
      // Sub
      state->pstate += CAR * ((unsigned long)rnval >= (unsigned long)shifted);
      state->pstate += OVF * ((rnval > 0 && shifted < 0 && result < 0) || (rnval < 0 && shifted > 0 && result > 0));
    } else {
      // Add
      state->pstate += CAR * ((unsigned long)result < (unsigned long)rnval);
      state->pstate += OVF * ((rnval > 0 && shifted > 0 && result < 0) || (rnval < 0 && shifted < 0 && result > 0));
    }
  }

  if (sf == 0) {
    result &= thirty_two_bit_mask;
  }

  *select_reg(rd, state) = result;
  return 0;
}

char reg_logical(int instr, state_t *state) {  // need to include the fact that 11111 encodes zero register
  int opc = select_bits(instr, 29, 30);
  int n = select_bits(instr, 21, 21);
  int rn = select_bits(instr, 5, 9);
  int rd = select_bits(instr, 0, 4);
  char sf = select_bits(instr, 31, 31);
  long shifted;
  //al_shift should be able to just be called in the wswitch (optional?)
  shifted = al_shift(instr, state);//retruns the shifted value from register (value in register remains unchanged)  
  
  
  switch (opc) {
    case 1:
      if (n == 0) {
         *select_reg(rd, state) = *select_reg(rn, state) | shifted;
      } else {
         *select_reg(rd, state) = *select_reg(rn, state) | ~(shifted);
      }
      break;
    case 2:
      if (n == 0) {
         *select_reg(rd, state) = *select_reg(rn, state) ^ shifted;
      } else { *select_reg(rd, state) = *select_reg(rn, state) ^ ~(shifted);
      }
      break;
    default:  //cases 0 and 3
      if (n == 0) {
         *select_reg(rd, state) = *select_reg(rn, state) & shifted;
      } else {
         *select_reg(rd, state) = *select_reg(rn, state) & ~(shifted);
      }
      break;
    break;
  }  
  if (sf == 0) {
    *select_reg(rd, state) &= thirty_two_bit_mask;
  }
  if (opc == 3) {
  state->pstate = 0;
  int sign;
  if (rd == ZERO_REG) {
    sign = 0;
  } else {
    sign = find_sign(sf, state->reg[rd]);
  }
  if (sign == 1) {
    state->pstate += NEG;
  }
  if (rd == ZERO_REG || state->reg[rd] == 0) {
    state->pstate += ZRO;
  }
}
  return 0;
}  // remeber cleansing upper half if 32 bits

char reg_multiply(int instr, state_t *state) {  // need to include zero register
//only ra may be zero register, (seemingly from the spec)
  char sf = select_bits(instr, 31, 31);
  int x = select_bits(instr, 15, 15);
  int rm = select_bits(instr, 16, 20);
  int ra = select_bits(instr, 10, 14);
  int rn = select_bits(instr, 5, 9);
  int rd = select_bits(instr, 0, 4);

  long value = *select_reg(rn, state) * *select_reg(rm, state);
  if (sf == 0) {
    value &= thirty_two_bit_mask;
  }
  if (x == 1) {
    *select_reg(rd, state) = *select_reg(ra, state) - value;
  } else {
    *select_reg(rd, state) = *select_reg(ra, state) + value;
  }
  if (sf == 0) {
    *select_reg(rd, state) &= thirty_two_bit_mask;
  }
  return 0;
}
