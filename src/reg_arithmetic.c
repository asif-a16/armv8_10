
///data processing instruction (register)

int find_sign(int sf, long value) {
    long sign;
    if (sf == 0) {
        sign = select_bits(value,31,31,0);
    } else {
        sign = select_bits(value,63,63,0);
    }
    return sign;
}

long lsl(int sf, long value, int num) {
    value <<= num;
    if (sf == 0x0) {
        value &= 0x0000FFFF;
    }
    return value
}

long lsr(int sf, long value, int num) {
    long result = ((unsigned long) value) >> num;
    if (sf == 0x0) { //may not be necessayr to do this? as value already 32 bits(check)
        result &= 0x0000FFFF;
    }
    return result
}

long asr(int sf, long value, int num) {
    if (sf == 1) {
        return (value >> num);
    } 
    int result &= 0x0000FFFF;
    long sign = find_sign(sf,value);
    int number = (int) result; 
    number >>= num;


    if (sf == 0x0) { //may not be necessary to do this?
        result &= 0x0000FFFF;
    }
    return result;
}

long ror(int sf, long value, int num) {
    int width;
    if (sd == 1) {
        width = 64;
    } else {
        width = 32;
    }
    int shift = num % width;
    long left = select_bits(instruction,0,shift,0) << (width-shift);
    long right = select_bits(instruction,shift,width-1,0);
    return left + right;
}

void al_shift(int instruction, state_t state) { //does not include bitwise negated in logical
    int sf      = select_bits(instruction,31,31,0);
    int al      = select_bits(instruction,24,24,0);
    int shift   = select_bits(instruction,22,23,0);
    int rm      = select_bits(instruction,16,20,0);
    int operand = select_bits(instruction,10,15,0);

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
                    state->reg[rm] = ror(sf,state->reg[rm],operand);
                } else {
                    //printf("error")
                }
                break;
            break;
        }
    }
}

void reg_arithmetic(int instruction, state_t state) {
    int opc = select_bits(instruction,29,30,0);    
    int rm  = select_bits(instruction,16,20,0);
    int rn  = select_bits(instruction,5,9,0);
    int rd  = select_bits(instruction,0,4,0);

    al_shift(instruciton,state);


    if (opc >> 1 == 0) { //add
        result = state->reg[rn] + state->reg[rm];
	} else { //sub
        result = state->reg[rn] - state->reg[rm];
    }
    if ((opc & 0x1) == 1) { //sets condition flags
        if (result == 0x0) {
            state->pstate |= ZRO;
        }
        //may destroy us in the future
    }
    state->reg[rd] = result;
}

void reg_logical(int instruction, state_t state) { //need to include the fact that 11111 encodes zero register
    int opc = select_bits(instruction,29,30,0);
    int n   = select_bits(instruction,21,21,0);
    int rm  = select_bits(instruction,16,20,0);
    int rn  = select_bits(instruction,5,9,0);
    int rd  = select_bits(instruction,0,4,0);

    al_shift(instruciton,state);
    if (rd != 0x1F) {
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
                    sign = find_sign(sf,state->reg[rd]);
                    if (sign == 0) {
                        state->pstate&~(NEG);
                    } else {
                        state->pstate|NEG;
                    }
                    if (state->reg[rd] == 0) {
                        state->pstate|ZRO;
                    }
                    state->pstate&~(CAR)&~(OVF);
                } 
        } 
    }
}//remeber cleansing upper half if 32 bits


void reg_multiply(int isntruction, state_t state) { //need to include zero register
    int sf      = select_bits(instruction,31,31,0);
    int x       = select_bits(instruction,15,15,0);
    int rm      = select_bits(instruction,16,20,0);
    int ra      = select_bits(instruction,10,14,0);
    int rn      = select_bits(instruction,5,9,0);
    int rd      = select_bits(instruction,0,4,0);

    int value = state->reg[rn]*state->reg[rm];
    if (x == 1) {
        state->reg[rd] = state->reg[ra] - value;
    } else {
        state->reg[rd] = state->reg[ra] + value;
    }

}
