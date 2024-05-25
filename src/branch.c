#include <stdio.h>
#include "emulate.h"
#include "utils.h"

void branch(int instr, state_t *state, char *mem) {
    switch(select_bits(instr, 30, 31, 0)) {
      case 0: // Unconditional
        state->pc += select_bits(instr, 0, 25, 0) * 4;
        break;
      case 1: // Conditional
      case 3: // Register
      default:
        fprintf(stderr, "Unrecognised instruction: %x\n", instr);
    }
}

char matches_condition(char cond, state_t *state) {
  switch(cond) {
    
  }
}

int main (void) {
    state_t state = {
		.pstate = 0xD
    };
    char mem = 1;

    branch(0xD61F03E0, &state, &mem);
}