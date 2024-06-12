#include "../emulate.h"

#define xn_bits_start 5
#define xn_bits_end 9
#define offset_start 10
#define offset_end 21
#define xm_start 16
#define xm_end 20
#define simm9_start 12
#define simm9_end 20
#define rt_start 0
#define rt_end 4
#define simm19_start 5
#define simm19_end 23


char sdt(int instruction, state_t *state, char *mem);