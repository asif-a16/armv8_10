#include "../emulate.h"

#define sf_start 31
#define sf_end 31
#define al_start 24
#define al_end 24
#define shift_start 22
#define shift_end 23
#define rm_start 16
#define rm_end 20
#define operand_start 10
#define operand_end 15
#define n_start 21
#define n_end 21
#define x_start 15
#define x_end 15
#define ra_start 10
#define ra_end 14


char reg_arithmetic(int instr, state_t *state);

char reg_logical(int instr, state_t *state);

char reg_multiply(int instr, state_t *state);