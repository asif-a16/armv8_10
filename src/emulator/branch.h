#include "../emulate.h"

#define cond_start 1
#define cond_end 3
#define simm26_start 0
#define simm26_end 25
#define br_start 30
#define br_end 31
#define simm19_start 5
#define simm19_end 23
#define xn_start 5
#define xn_end 9

char branch(int instruction, state_t *state);