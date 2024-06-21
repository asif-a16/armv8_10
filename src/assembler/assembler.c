#include "assembler.h"

#include <stdio.h>

#include "parser.h"

//makes binary number for arithmemtic and logic operations
void arith_logic(instr_t instr, int *bin, int pos) {
  int out = instr.sf << sf_loc;
  out |= OPCODE(instr.type) << opcode_loc;

  if (instr.is_immediate) {
    // Immediate
    out |= 0x1 << imm_bit_loc;
    if (M(instr.type)) {
      // Wide Move
      out |= imm_wide_mask << wide_loc;
      out |= (instr.shift_amount & imm_sh_mask) << imm_shift_loc;
      out |= (instr.imm & imm_imm_mask) << imm_imm_loc;
    } else {
      // Arithmetic
      out |= ari_mask << arith_loc;
      out |= (instr.shift_amount > 0) << ari_shift_loc;
      out |= (instr.imm & ari_imm_mask) << ari_imm_loc;
      out |= instr.rsrc << ari_rsrc_loc;
    }
  } else {
    // Register
    out |= reg_mask << reg_loc;
    out |= OPR(instr.type) << reg_opr_loc;
    out |= instr.shift << reg_shift_loc;
    out |= N(instr.type) << reg_n_loc;
    out |= instr.rsrc2 << reg_rsrc2_loc;
    out |= (instr.shift_amount & reg_sh_mask) << reg_snum_loc;
    out |= instr.rsrc << reg_rsrc_loc;
  }
  out |= instr.rdest;
  bin[pos] = out;
}

//makes binary number of r mutliplication
void mult(instr_t instr, int *bin, int pos) {
  int out = instr.sf << sf_loc;
  out |= mul_mask << mul_opc_loc;
  out |= instr.rsrc2 << mul_rsrc2_loc;
  out |= N(instr.type) << mul_n_loc;
  out |= instr.rsrc3 << mul_rsrc3_loc;
  out |= instr.rsrc << mul_rsrc_loc;
  out |= instr.rdest;
  bin[pos] = out;
}

//makes binary number for mem access
void mem_acc(instr_t instr, int *bin, int pos) {
  int out = instr.sf << mem_sf_loc;
  if (instr.memory_access == LIT) {
    // Literal
    out |= mem_lit_mask << mem_lit_loc;
    out |= (instr.imm & mem_lit_imm_mask) << mem_lit_imm;
  } else {
    // SDT
    out |= mem_sdt_mask << mem_sdt_loc;
    out |= M(instr.type) << mem_m_loc;
    out |= instr.rsrc << mem_rsrc_loc;
    switch (instr.memory_access) {
      case UNS:
        // Unsigned
        out |= one_mask << mem_uns_loc;
        out |= (instr.imm & mem_uns_imm_mask) << mem_imm_uns;
        break;
      case REG:
        // Register
        out |= one_mask << mem_reg_loc;
        out |= mem_reg_mask << mem_reg2_loc;
        out |= instr.rsrc2 << mem_rsrc2_loc;
        break;
      default:
        // Pre/Post
        out |= (instr.imm & mem_pp_mask) << mem_pimm_loc;
        out |= (instr.memory_access == PRE) << mem_pre_loc;
        out |= one_mask << mem_pp_loc;
    }
  }
  out |= instr.rdest;
  bin[pos] = out;
}


//makes binary number for branching operations
void branch(instr_t instr, int *bin, int pos) {
  char opcode = OPCODE(instr.type);
  int out = opcode << bra_op_loc;
  out |= bra_mask << bra_loc;
  switch (opcode) {
    case 0:
      out |= (instr.imm & bra_0_imm_mask);
      break;
    case 1:
      out |= (instr.imm & bra_1_imm_mask) << bra_imm_loc;
      out |= instr.cond;
      break;
    case 3:
      out |= bra_3_mask << bra_code_loc;
      out |= instr.rsrc << bra_rsrc_loc;
      break;
  }
  bin[pos] = out;
}

//given coorect parameters, call the respective functions 
//for binary number construction
void assemble(instr_t *instrs, int instrs_count, int *bin) {
  for (int i = 0; i < instrs_count; i++) {
    instr_t instr = instrs[i];

    if (instr.type == INT) {
      bin[i] = instr.special;
      continue;
    } 

    switch (instr.type >> ass_type_loc) {
      case 0:
        arith_logic(instr, bin, i);
        break;
      case 1:
        mult(instr, bin, i);
        break;
      case 2:
        mem_acc(instr, bin, i);
        break;
      case 3:
        branch(instr, bin, i);
        break;
    }
  }
}