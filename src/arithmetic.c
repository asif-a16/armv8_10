#include "emulate.h"

#define opc_mask   0x60000000
#define sh_mask    0x00400000
#define imm12_mask 0x003FFC00
#define rn_mask    0x000003E0
#define rd_mask    0x0000001F
#define sf_mask    0x10000000
#define w_mask     0x0000FFFF 

//skipped optional SP cases
//magic numbers needs fixing

void arithmetic(int instruction, state_t *state, char *mem) {
	int masked = (opc_mask & instruction)>>9;
    int rn    = (rn_mask & instruction)>>5;
	int imm12 = (imm12_mask & instruction) >> 10;
	int sh    = (sh_mask & instruction)>>22;
	int rd    = (rd_mask & instruction);
	int sf    = (sf_mask & instruction)>>31;
	int result;
    
    if (sh != 0) { //shifting immediate flag
        imm12 <<= 12;
    }

	if (masked >> 1 == 0) { //add
        result = state->reg[rn] + imm12;
	} else { //sub
        result = state->reg[rn] - imm12;
    }
    
    if ((masked & 0x1) == 1) {
        if (result == 0x0) {
            state->pstate |= ZRO;
        }
        //may destroy us in the future
    }
    if (sf == 0x0 && ((result & 0x0000FFFF) != result )) {
        printf("bruh writing 64 bit into 32 is CRAZY");
    }

}




void wide_move(int instruction, state_t *state, char *mem) {
    
}
