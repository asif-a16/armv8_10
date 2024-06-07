#include "imm_arithmetic.h"

#include <stdio.h>

#include "emulate.h"
#include "utils.h"

// skipped optional SP cases
// magic numbers needs fixing

char imm_arithmetic(int instr, state_t *state) { //gets instruction
  int opc = select_bits(instr, 29, 30); //splits into sections of the instruction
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

char wide_move(int instr, state_t *state) { //takes in the struction
  int opc = select_bits(instr, 29, 30);
  int hw = select_bits(instr, 21, 22);
  long imm16 = select_bits(instr, 5, 20);
  int rd = select_bits(instr, 0, 4);
  int sf = select_bits(instr, 31, 31);
  int shift;

  if (sf == 0x1) { //read spec for why
    shift = hw * 16;
    imm16 <<= shift;
  } else {
    if (hw == 0x1) {
      shift = 16;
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
    case 3: //switches 2 sections around in a string of bits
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
