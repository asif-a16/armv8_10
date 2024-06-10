#include "../emulate.h"

//define values(so no magic numbers)
#define opc_start 29
#define opc_end 30
#define rn_start 5
#define rn_end 9
#define imm12_start 10
#define imm12_end 21
#define sh_start 22
#define sh_end 22
#define rd_start 0
#define rd_end 4
#define dp_sf_start 31 
#define dp_sf_end 31
#define hw_start 21
#define hw_end 22
#define imm16_start 5
#define imm16_end 20

#define dpi_imm_sh_shift 12
#define dp_wide_hw_shift 16

#define _64_bit_reg_size 63

char imm_arithmetic(int instruction, state_t *state);

char wide_move(int instruction, state_t *state);