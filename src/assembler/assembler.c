#include <assembler.h>

char arith_logic(instr_t instr, int *bin, int pos) {
  int out = 0;
  out |= instr.sf << 31;
  out |= instr.type & OPCODE << 29;

  if (instr.is_immediate) {
    out |= 1 << 28;
    if (instr.type & M) {
        // Wide Move
        out |= 5 << 23;

    } else {
        // Arithmetic
        out |= 2 << 23;
    }
  } else {

  }
  out |= instr.rdest;
  bin[pos] = out;
}

char mult(instr_t instr, int *bin, int pos) {
  int out = 0;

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