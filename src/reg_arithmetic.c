#include "emulate.h"
#include "reg_arithmetic.h"
#include "utils.h"

///data processing instr (register)

int find_sign(int sf, long value) {
    long sign;
    if (sf == 0) {
        sign = select_bits(value,31,31);
    } else {
        sign = select_bits(value,63,63);
    }
    return sign;
}

long lsl(int sf, long value, int num) {
    value <<= num;
    if (sf == 0x0) {
        value &= 0x0000FFFF;
    }
    return value;
}

long lsr(int sf, long value, int num) {
    long result = ((unsigned long) value) >> num;
    if (sf == 0x0) { //may not be necessayr to do this? as value already 32 bits(check)
        result &= 0x0000FFFF;
    }
    return result;
}

long asr(int sf, long value, int num) {
    if (sf == 1) {
        return (value >> num);
    } 
    int result = value & 0x0000FFFF;
    int number = (int) result; 
    number >>= num;


    if (sf == 0x0) { //may not be necessary to do this?
        result &= 0x0000FFFF;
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
    long left = select_bits(instr,0,shift) << (width-shift);
    long right = select_bits(instr,shift,width-1);
    return left + right;
}

char al_shift(int instr, state_t *state) { //does not include bitwise negated in logical
    int sf      = select_bits(instr,31,31);
    int al      = select_bits(instr,24,24);
    int shift   = select_bits(instr,22,23);
    int rm      = select_bits(instr,16,20);
    int operand = select_bits(instr,10,15);

    if (rm != 0x1F) {
        switch(shift) {
            case 0:
                state->reg[rm] = lsl(sf,state->reg[rm],operand);
                break;
            case 1:
                state->reg[rm] = lsr(sf,state->reg[rm],operand);
                break;
            case 2:
                state->reg[rm] = asr(sf,state->reg[rm],operand);
                break;
            case 3:
                if (al == 0) {
                    state->reg[rm] = ror(instr,sf,state->reg[rm],operand);
                    break;
                }
            default:
                return 1;
        }
    }

    return 0;
}


char reg_arithmetic(int instr, state_t *state) {
    int sf      = select_bits(instr,31,31);
    int opc     = select_bits(instr,29,30);    
    int rm      = select_bits(instr,16,20);
    int rn      = select_bits(instr,5,9);
    int rd      = select_bits(instr,0,4);

    printf("%x\n", instr);

    al_shift(instr,state);
    int carry;
    long result;
    if (opc >> 1 == 0) { //add
        result = state->reg[rn] + state->reg[rm];
        if (sf == 0) {
            result &= 0x0000FFFF;
        }
        carry = 0;
        if (result < state->reg[rm]) {
            carry = 1;
        }
	} else { //sub
        result = state->reg[rn] - state->reg[rm];
        if (sf == 0) {
            result &= 0x0000FFFF;
        }
        carry = 1;
        if (state->reg[rn] < state->reg[rm]) {
            carry = 0;
        }
    }

    printf("S: %x\n", state->pstate);

    if ((opc & 0x1) == 1) { //sets condition flags
        state->pstate = 0;
        if (result == 0x0) {
            state->pstate |= ZRO;
        }
        if (find_sign(sf,result) == 1) {
            state->pstate |= NEG;
        } 
        
        if (carry == 0) {
            state->pstate |= CAR;
        }

        //may destroy us in the future
    }
    state->reg[rd] = result;

    printf("F: %x\n", state->pstate);

    if (sf==0) {
        state->reg[rd] &= 0x0000FFFF;
    }
    return 0;
}

char reg_logical(int instr, state_t *state) { //need to include the fact that 11111 encodes zero register
    int opc = select_bits(instr,29,30);
    int n   = select_bits(instr,21,21);
    int rm  = select_bits(instr,16,20);
    int rn  = select_bits(instr,5,9);
    int rd  = select_bits(instr,0,4);
    char sf = select_bits(instr,21,21);

    int ret = al_shift(instr,state);

    switch(opc) {
        case 1:
            if (n == 0) {
                state->reg[rd] = state->reg[rn] | state->reg[rm];
            } else {
                state->reg[rd] = state->reg[rn] | ~(state->reg[rm]);
            }
        case 2:
            if (n == 0) {
                state->reg[rd] = state->reg[rn] ^ state->reg[rm];
            } else {
                state->reg[rd] = state->reg[rn] ^ ~(state->reg[rm]);
            }
        case 0:
        case 3:
            if (n == 0) {
                state->reg[rd] = state->reg[rn] & state->reg[rm];
            } else {
                state->reg[rd] = state->reg[rn] & ~(state->reg[rm]);
            }
            if (opc == 3) {
                int sign = find_sign(sf,state->reg[rd]);
                if (sign == 0) {
                    state->pstate&=~NEG;
                } else {
                    state->pstate|=NEG;
                }
                if (state->reg[rd] == 0) {
                    state->pstate|=ZRO;
                }
                state->pstate&=~(CAR|OVF);
            } 
    }   
    return ret; 
}//remeber cleansing upper half if 32 bits


char reg_multiply(int instr, state_t *state) { //need to include zero register
    int x       = select_bits(instr,15,15);
    int rm      = select_bits(instr,16,20);
    int ra      = select_bits(instr,10,14);
    int rn      = select_bits(instr,5,9);
    int rd      = select_bits(instr,0,4);

    int value = state->reg[rn]*state->reg[rm];
    if (x == 1) {
        state->reg[rd] = state->reg[ra] - value;
    } else {
        state->reg[rd] = state->reg[ra] + value;
    }

    return 0;
   
}