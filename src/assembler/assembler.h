#include "parser.h"

#define sf_loc           31
#define opcode_loc       29
#define imm_bit_loc      28
#define wide_loc         23
#define imm_shift_loc    21
#define imm_imm_loc      5
#define imm_wide_mask    0x5
#define imm_sh_mask      0x3
#define imm_imm_mask     0xFFFF

#define arith_loc        23
#define ari_shift_loc    22
#define ari_imm_loc      10
#define ari_rsrc_loc     5
#define ari_mask         0x2
#define ari_imm_mask     0xFFF

#define reg_loc          25
#define reg_opr_loc      24
#define reg_shift_loc    22
#define reg_n_loc        21
#define reg_rsrc2_loc    16
#define reg_snum_loc     10
#define reg_rsrc_loc     5
#define reg_mask         0x5
#define reg_sh_mask      0x3F

#define mul_opc_loc      24
#define mul_rsrc2_loc    16
#define mul_n_loc        15
#define mul_rsrc3_loc    10
#define mul_rsrc_loc     5
#define mul_mask         0x1B

#define mem_sf_loc       30
#define mem_lit_loc      27
#define mem_lit_imm      5
#define mem_sdt_loc      27
#define mem_m_loc        22
#define mem_rsrc_loc     5
#define mem_uns_loc      24
#define mem_imm_uns      10
#define mem_reg_loc      21
#define mem_reg2_loc     11
#define mem_rsrc2_loc    16
#define mem_pimm_loc     12
#define mem_pre_loc      11
#define mem_pp_loc       10
#define mem_lit_mask     0x3
#define mem_lit_imm_mask 0x7FFFF
#define mem_sdt_mask     0x17
#define mem_uns_imm_mask 0xFFF
#define mem_reg_mask     0xD
#define mem_pp_mask      0x1FF

#define bra_op_loc       30
#define bra_loc          26
#define bra_imm_loc      5
#define bra_code_loc     16
#define bra_rsrc_loc     5
#define bra_mask         0x5
#define bra_0_imm_mask   0x3FFFFFF
#define bra_1_imm_mask   0x7FFFF
#define bra_3_mask       0x21F

#define ass_type_loc     5
#define one_mask         0x1


void assemble(instr_t *instrs, int instrs_count, int *bin);