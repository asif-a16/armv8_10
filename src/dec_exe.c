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

char dec_exe(int instruction, state_t *state, char *mem) {
	if (instruction == 0x8a000000) return 1;
	switch (find_four_set(instruction)) {
		case 'i' : //data processing instruciton (immediate)
			switch (opi(instruction)) {
				case 'a':
					imm_arithmetic(instruction, state, mem);
					break;
				case 'w':
				case 'e': //error
				break;
			}
			break;
		case 'r': //data processing instruction (register)
			break;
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
