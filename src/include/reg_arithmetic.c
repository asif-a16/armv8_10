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

long ror(int instr, int sf, long value, int num) {
  int width;
  if (sf == 1) {
    width = 64;
  } else {
    width = 32;
  }
  int shift = num % width;
  long left = select_bits(instr, 0, shift) << (width - shift);
  long right = select_bits(instr, shift, width - 1);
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
          result = ror(instr, sf, state->reg[rm], operand);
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
  int carry = 0;
  long result;
  if (opc >> 1 == 0) {  // add
    result = *select_reg(rn, state) + shifted;
    if (sf == 0) {
      result &= thirty_two_bit_mask;
    }
    if (extended_num(sf,result) < shifted) {
      carry = 1;
    }
  } else {  // sub
    result = *select_reg(rn, state) - shifted;
    if (sf == 0) {
      result &= thirty_two_bit_mask;
    }
    if (*select_reg(rn, state) >= shifted) {
      carry = 1;
    }
  }

  if (opc & 0x1) {  // sets condition flags
    state->pstate = 0;
    if (result == 0x0) {
      state->pstate |= ZRO;
    } else {
      state->pstate |= ~ZRO;
    }
    if (find_sign(sf, result) == 1) {
      state->pstate |= NEG;
    } else {
      state->pstate |= ~NEG;
    }

    if (carry) {
      state->pstate |= CAR;
    } else {
      state->pstate |= ~CAR;
    }
    if (overflowed(*select_reg(rn, state), shifted, result)) {
      state->pstate |= OVF;
    } else {
      state->pstate |= ~OVF;
    }

    // may destroy us in the future
  }

  *select_reg(rd, state) = result;

  if (sf == 0) {
    *select_reg(rd, state) &= thirty_two_bit_mask;
  }
  return 0;
}

char reg_logical(int instr, state_t *state) {  // need to include the fact that 11111 encodes zero register
  int opc = select_bits(instr, 29, 30);
  int n = select_bits(instr, 21, 21);
  int rn = select_bits(instr, 5, 9);
  int rd = select_bits(instr, 0, 4);
  char sf = select_bits(instr, 31, 31);
  long shifted;

  shifted = al_shift(instr, state);//retruns the shifted value from register (value in register remains unchanged)

  if (sf == 0) {
        shifted &= thirty_two_bit_mask;
        shifted &= thirty_two_bit_mask;
        shifted &= thirty_two_bit_mask;
      }
  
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
    case 0:
    case 3:
      if (n == 0) {
         *select_reg(rd, state) = *select_reg(rn, state) & shifted;
      } else {
         *select_reg(rd, state) = *select_reg(rn, state) & ~(shifted);
      }

      if (opc == 3) {
        int sign;
        if (rd == ZERO_REG) {
          sign = 0;
        } else {
          sign = find_sign(sf, state->reg[rd]);
        }
        if (sign == 0) {
          state->pstate &= ~NEG;
        } else {
          state->pstate |= NEG;
        }
        if (rd == ZERO_REG || state->reg[rd] == 0) {
          state->pstate |= ZRO;
        }
        state->pstate &= ~(CAR | OVF);
      }
      break;
    break;
  }
  if (sf == 0) {
    *select_reg(rd, state) &= thirty_two_bit_mask;
    *select_reg(rn, state) &= thirty_two_bit_mask;
    shifted &= thirty_two_bit_mask;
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
