#include "dec_exe.h"
#include <stdio.h>
#include "branch.h"
#include <stdbool.h>
#include "arithmetic.h"
#include "sdt.h"

#define dpi_mask      0x1C000000
#define data_proc_imm 0x10000000
#define dpr_mask      0x0E000000
#define data_proc_reg 0x0A000000
#define ls_mask       0x0A000000
#define load_store    0x08000000
#define b_mask        0x14000000
#define branches      0x14000000

#define opi_mask  0x03800000
#define opi_arith 0x01000000
#define opi_wide  0x02800000

#define ARITH 0x01000000 
#define BLGIC 0x00000000
#define MULTI 0x11000000

#define DPIR_ARITH 0x010>>=2
#define DPIR_BLGIC 0
#define DPIR_MULTI 0x110>>=2 //sign may cause problem

char find_four_set(int instruction) {
	if ((instruction & dpi_mask) == data_proc_imm) {
		return 'i';	
	} else if ((instruction & dpr_mask) == data_proc_reg) {
		return 'r';
	} else if ((instruction & ls_mask) == load_store) {
		return 'l';
	} else if ((instruction & b_mask) == branches) {
		return 'b';
	}
	return 'e'; //error
}

char opi(int instruction) {
	int masked = instruction & opi_mask;
	if (masked == opi_arith) {
		return 'a';
	} else if (masked == opi_wide) {
		return 'w';
	}
	return 'e'; // error
}

char opr(int instruction) {
	if (select_bits(instruction,21,24,3) == DPIR_ARITH) {
		return 'a';
	} else if (select_bits(instruction,24,24,0) == DPIR_BLGIC) {
		return 'b';
	} else if (select_bits(instruction,21,24,64) == DPIR_MULTI) { //64 may not be aligned with M
		return 'm';
	}
	return 'e';
}

char dec_exe(int instruction, state_t *state, char *mem) {
	if (instruction == 0x8a000000) return 1;
	switch (find_four_set(instruction)) {
		case 'i' : //data processing instruciton (immediate)
			switch (opi(instruction)) {
				case 'a':
					imm_arithmetic(instruction, state);
					break;
				case 'w':
					wide_move(instruciton, state);
				case 'e': //error
				break;
			}
			break;
		case 'r': //data processing instruction (register)
			switch (opr(instruction)) {
				case 'a':
					break;
				case 'b':
					break;
				case 'm':
					break;
				break;
			}
		case 'l': //load and store
			sdt(instruction, state, mem);
			break;
		case 'b': //branch
			branch(instruction, state, mem);
			break;
		case 'e': //error
			break; 
	}
	state->pc += 4;
	return 0;
}
