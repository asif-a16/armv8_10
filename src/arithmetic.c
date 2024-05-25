
#define opc_mask 0x60000000
#define add      0x00000000
#define adds     0x20000000
#define sub      0x40000000
#define subs     0x60000000


void arithmetic(int instruction, state_t * state,char *mem) {
	int masked = opc_mask & instruction;
	switch(masked>>29) {
		case :
		case :
		case :
		case :
		case :
		break;
	}
}
