#include "../emulate.h"

#define HALT_INSTR 0x8a000000 //HLT instruction

#define op0_start 26
#define op0_end 28
#define opi_start 23
#define opi_end 25
#define op0two_start 25
#define op0two_end 27

state_t execute(char *mem);