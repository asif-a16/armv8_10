#include "assembler.h"

#include <stdio.h>

#include "parser.h"

void arith_logic(instr_t instr, int *bin, int pos) {
  int out = instr.sf << 31;
  out |= OPCODE(instr.type) << 29;

  if (instr.is_immediate) {
    // Immediate
    out |= 0x1 << 28;
    if (M(instr.type)) {
      // Wide Move
      out |= 0x5 << 23;
      out |= (instr.imm2 & 0x3) << 21;
      printf("IMM: %x\n", instr.imm);
      out |= (instr.imm & 0xFFFF) << 5;
    } else {
      // Arithmetic
      out |= 0x2 << 23;
      out |= (instr.shift_amount > 0) << 22;
      out |= (instr.imm & 0xFFF) << 10;
      out |= instr.rsrc << 5;
    }
  } else {
    // Register
    out |= 0x5 << 25;
    out |= OPR(instr.type) << 24;
    out |= instr.shift << 22;
    out |= N(instr.type) << 21;
    out |= instr.rsrc2 << 16;
    out |= (instr.shift_amount & 0x3F) << 10;
    out |= instr.rsrc << 5;
  }
  out |= instr.rdest;
  printf("Instruction: %s\n", debug_instr(instr));
  bin[pos] = out;
}

void mult(instr_t instr, int *bin, int pos) {
  int out = instr.sf << 31;
  out |= 0x1B << 24;
  out |= instr.rsrc2 << 16;
  out |= N(instr.type) << 15;
  out |= instr.rsrc3 << 10;
  out |= instr.rsrc << 5;
  out |= instr.rdest;
  bin[pos] = out;
}

void mem_acc(instr_t instr, int *bin, int pos) {
  int out = instr.sf << 30;
  if (instr.memory_access == LIT) {
    // Literal
    out |= 0x3 << 27;
    out |= (instr.imm & 0x7FFFF) << 5;
  } else {
    // SDT
    out |= 0x17 << 27;
    out |= M(instr.type) << 22;
    out |= instr.rsrc << 5;
    switch (instr.memory_access) {
      case UNS:
        // Unsigned
        out |= 0x1 << 24;
        out |= (instr.imm & 0xFFF) << 10;
        break;
      case REG:
        // Register
        out |= 0x1 << 21;
        out |= 0xD << 11;
        out |= instr.rsrc2 << 16;
        break;
      default:
        // Pre/Post
        out |= (instr.imm & 0x1FF) << 12;
        out |= (instr.memory_access == PRE) << 11;
        out |= 0x1 << 10;
    }
  }

  out |= instr.rdest;
  bin[pos] = out;
}

void branch(instr_t instr, int *bin, int pos) {
  char opcode = OPCODE(instr.type);
  int out = opcode << 30;
  out |= 0x5 << 26;
  switch (opcode) {
    case B:
      out |= (instr.imm & 0x3FFFFFF);
      break;
    case BCOND:
      out |= (instr.imm & 0x7FFFF) << 5;
      out |= instr.cond;
      break;
    case BR:
      out |= 0x21F << 16;
      out |= instr.rsrc << 5;
      break;
  }
  bin[pos] = out;
}

void assemble(instr_t *instrs, int instrs_count, int *bin) {
  for (int i = 0; i < instrs_count; i++) {
    instr_t instr = instrs[i];

    printf("Assembling instruction: %s\n", debug_instr(instr));
    if (instr.type == INT) {
      bin[i] = instr.special;
      continue;
    } 

    switch (instr.type >> 5) {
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