#include "dec_exe.h"

state_t execute(char *mem) {
	state_t state = { .pstate = 0xD};
	while (!dec_exe(fetch(&state, mem), &state, mem)) {}
	return state;
}

int fetch(state_t *state, char *mem) {
	return *((int *)(mem + state->pc));
}