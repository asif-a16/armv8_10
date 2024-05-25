#include "arithmetic.h"
#include "emulate.h"
#include "utils.h"
#include <stdio.h>

#define opc_mask   0x60000000
#define sh_mask    0x00400000
#define imm12_mask 0x003FFC00
#define rn_mask    0x000003E0
#define rd_mask    0x0000001F
#define sf_mask    0x10000000
#define w_mask     0x0000FFFF 

//skipped optional SP cases
//magic numbers needs fixing

char arithmetic(int instruction, state_t *state) {
	int opc   = select_bits(instruction,29,30);
    int rn    = select_bits(instruction,5,9);
	int imm12 = select_bits(instruction,10,21);
	int sh    = select_bits(instruction,22,22);
	int rd    = select_bits(instruction,0,4);
	int sf    = select_bits(instruction,31,31);
	int result;


    printf("%x\n", instruction);
    
    if (sh != 0) { //shifting immediate flag
        imm12 <<= 12;
    }

    int carry;


	if (opc >> 1 == 0) { //add
        result = state->reg[rn] + imm12;
        if (sf == 0) {
            result &= 0x0000FFFF;
        }
        carry = 0;
        if (result < imm12) {
            carry = 1;
        }
	} else { //sub
        result = state->reg[rn] - imm12;
        if (sf == 0) {
            result &= 0x0000FFFF;
        }
        carry = 1;
        if (state->reg[rn] < imm12) {
            carry = 0;
        }
    }
    
    if ((opc & 0x1) == 1) { //set flag command
        if (result == 0x0) {
            state->pstate |= ZRO;
        }
        //may destroy us in the future
        if (carry == 0) {
            state->pstate |= CAR;
        } else {
            state->pstate |= ~CAR;
        }
    }

    if (sf == 0x0 && ((result & 0x0000FFFF) != result )) {
        // printf("bruh writing 64 bit into 32 is CRAZY");
        return 1;
    }
    state->reg[rd] = result;
    return 0;
}




char wide_move(int instruction, state_t *state) {
    int opc   = select_bits(instruction,29,30);
    int hw    = select_bits(instruction,21,22);
    int imm16 = select_bits(instruction, 5,20);
	int rd    = select_bits(instruction,0,4);
	int sf    = select_bits(instruction,31,31);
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

    switch (opc) {
        case 0:
            state->reg[rd] = ~(imm16 <<= shift);
            if (sf == 0x1) {
                state->reg[rd] &= 0x0000FFFF;
            }
            break;
        case 2:
            state->reg[rd] = imm16; 
            break;
        case 3:
            int first_part = select_bits(state->reg[rd],hw*16+16,63)<<(hw*16+16); //sign may cause problem?
            int second_part = select_bits(state->reg[rd],hw*16-1,0);
            state->reg[rd] = first_part + (imm16<<=(hw*16)) + second_part;
            break;
        break;
    }

    if (sf == 0x0) {
        state->reg[rd] &= 0x0000FFFF;
    }
    return 0;
}
