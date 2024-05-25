#include <stdio.h>
#include "dec_exe.h"
#include "branch.h"
#include "arithmetic.h"
#include "reg_arithmetic.h"
#include "sdt.h"
#include "utils.h"

char dec_exe_int(int instr, state_t *state, char *mem) {
	switch(select_bits(instr, 26, 28)) {
		case 4:
			switch(select_bits(instr, 23, 25)) {
				case 2:
					return arithmetic(instr, state);
					break;
				case 5:
					return wide_move(instr, state);
			}
			break;
		case 5:
			int ret = branch(instr, state);
    		state-> pc -= 4;
			return ret;
		default:
			switch(select_bits(instr, 25, 27)) {
				case 5:
					// Data Processing (REGISTER)
					if ((instr >> 28) & 1) {
						if(select_bits(instr, 21, 24) == 8) {
							return reg_multiply(instr, state);
						}
						return 1;
					} else {
						if ((instr >> 24) & 1) {
							if ((instr >> 21) & 1) {
								return 1;
							}
							return reg_arithmetic(instr, state);
						}
						return reg_logical(instr, state);
					}
					break;
				case 4:
				case 6:
					return sdt(instr, state, mem);
			}
	}
	return 1;
}

char dec_exe(int instr, state_t *state, char *mem) {
	if (instr == 0x8a000000) return 1;
	int ret = dec_exe_int(instr, state, mem);
	// switch (find_four_set(instruction)) {
	// 	case 'r': //data processing instruction (register)
	// 		switch (opr(instruction)) {
	// 			case 'a':
	// 				break;
	// 			case 'b':
	// 				break;
	// 			case 'm':
	// 				break;
	// 			break;
	// 		}
	// }

	state->pc += 4;
	return ret;
	
}
