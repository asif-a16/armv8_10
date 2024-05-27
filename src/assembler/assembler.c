#include <assembler.h>

char arith_logic(instr_t instr, int *bin, int pos) {
  int out = instr.sf << 31;
  out |= (instr.type & OPCODE) << 29;

  if (instr.is_immediate) {
    // Immediate
    out |= 1 << 28;
    if (instr.type & M) {
      // Wide Move
      out |= 5 << 23;
      out |= (instr.imm2 & 0x3) << 21;
      out |= (instr.imm & 0xFFFF) << 5;
    } else {
      // Arithmetic
      out |= 2 << 23;
      out |= (instr.shift_amount > 0) << 22;
      out |= (instr.imm & 0xFFF) << 10;
      out |= instr.rsrc << 5;
    }
  } else {
    // Register
    out |= 5 << 25;
    out |= (instr.type & OPR) << 24;
    out |= instr.shift << 22;
    out |= (instr.type & N) << 21;
    out |= instr.rsrc2 << 16;
    out |= (instr.shift_amount & 0x3F) << 10;
    out |= instr.rsrc << 5;
  }
  out |= instr.rdest;
  bin[pos] = out;
}

char mult(instr_t instr, int *bin, int pos) {
  int out = instr.sf << 31;
  out |= 0x1B << 24;
  out |= instr.rsrc2 << 16;
  out |= (instr.type & N) << 15;
  out |= instr.rsrc3 << 10;
  out |= instr.rsrc << 5;
  out |= instr.rdest;
  bin[pos] = out;
}

char mem_acc(instr_t instr, int *bin, int pos) {
  int out = 0;

  bin[pos] = out;
}

char branch(instr_t instr, int *bin, int pos) {
  int out = 0;

  bin[pos] = out;
}

char assemble(instr_t *instrs, int instrs_count, int *bin) {
  for (int i = 0; i < instrs_count; i++) {
    instr_t instr = instrs[i];

    char res;
    switch (instr.type >> 5) {
      case 0:
        res = arith_logic(instr, bin, i);
        break;
      case 1:
        res = mult(instr, bin, i);
        break;
      case 2:
        res = mem_acc(instr, bin, i);
        break;
      case 3:
        res = branch(instr, bin, i);
        break;
      default:
        return 1;
    }

    if (res) return 1;
  }
  return 0;
}