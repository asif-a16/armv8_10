#include "../emulate.h"

#define thirty_two_bit_mask 0xFFFFFFFF

int select_bits(int input, char start, char end);

long *select_reg(int reg, state_t *state);

long extended_num(int sf, long number);//gives number in 32 bits if sf == 0, otherwise 64 bits

char overflowed(long num, long num2, long result, char sub) ; // return 1 if overflow, otherwise 0

long sign_extend(int simm, int n);

long select_bits_long(long input, char start, char end);