
#define opc_mask   0x60000000
#define sh_mask    0x00400000
#define imm12_mask 0x003FFC00
#define rn_mask    0x000003E0
#define rd_mask    0x0000001F
#define sf_mask    0x10000000


//skipped optional SP cases
//magic numbers needs fixing



void add(int instruction, state_t *state, char *mem) {
	int rn    = (rn_mask & instruction)>>5;
	int imm12 = (imm12_mask & instruction) >> 10;
	int sh    = (sh_mask & instruction)>>22;
	int rd    = (rd_mask & instruction);
	int sf    = (sf_mask & instruction)>>31;
	int result;
	if (sh == 0) {
		result = state.reg[rn] + imm12;
	} else {
		imm12 <<= 12;
		result = state.reg[rn] + imm12;
	}
	state.reg[rd] = result;
}



void arithmetic(int instruction, state_t *state,char *mem) {
	int masked = opc_mask & instruction;
	switch(masked>>29) {
		case 0:
		case 1:
		case 10:
		case 11:
		break;
	}
	int result = reg[rd_mask & instruction];
	if ((result>>31) == 1) {
		pstate &= NEG;
	} else if (result == 0) {
		pstate &= ZRO;
	} else if ()

}
