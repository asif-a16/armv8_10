#include "../emulate.h"

//define values(so no magic numbers)

#define imm12_start 10
#define imm12_end 21
#define sh_start 22
#define sh_end 22
#define dp_sf_start 31 
#define dp_sf_end 31
#define hw_start 21
#define hw_end 22
#define imm16_start 5
#define imm16_end 20

#define dpi_imm_sh_shift 12
#define dp_wide_hw_shift 16


char imm_arithmetic(int instruction, state_t *state);

char wide_move(int instruction, state_t *state);