#include "../emulate.h"

#define HALT_INSTR 0x8a000000

state_t execute(char *mem);