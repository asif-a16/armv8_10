#include "sdt.h"

#include <stdio.h>

#include "utils.h"

long get_at_mem(char *mem, long loc) {
  return *((long *)(mem + loc));
}

void put_to_mem(char *mem, long loc, state_t *state, int rt) {
  *((long *)(mem + loc)) = *select_reg(rt, state);
}

char sdt(int instr, state_t *state, char *mem) {
  char sf = (instr >> 30) & 1;
  int rt = select_bits(instr, rt_start, rt_end);

  if (instr & 1 << 31) {
    // Single Data Transfer
    char load = (instr >> 22) & 1;
    int xn_bits = select_bits(instr, xn_bits_start, xn_bits_end);
    long xn = *select_reg(xn_bits, state);
    long loc;
    if (instr & 1 << 24) {
      // Unsigned Offset
      // printf("A: %x\n", select_bits(instr, 10, 21));
      // printf("B: %x\n", sf);
      int offset = select_bits(instr, offset_start, offset_end);
      loc = xn + offset * (sf ? 8 : 4);
      printf("%lx\n", loc);
    } else if (instr & 1 << 21) {
      // Register Offset
      int xm = select_bits(instr, xm_start, xm_end);
      loc = xn + *select_reg(xm, state);
    } else {
      // IMPORTANT! I am adding it before applying the actual load / store here.
      // This is not what it says in the spec, but I dont think it matters. I may be wrong - tom.
      int simm9 = sign_extend(select_bits(instr, simm19_start, simm19_end), 9);
      *select_reg(select_bits(instr, xn_bits_start, xn_bits_end), state) += simm9;
      if (instr & (1 << 11)) {
        // Pre-Index
        loc = xn + simm9;
      } else {
        // Post Index
        loc = xn;
      }
    }
    if (load) {
      *select_reg(rt, state) = get_at_mem(mem, loc);
    } else {
      put_to_mem(mem, loc, state, rt);
    }
  } else {
    // Load Literal
    int simm19 = select_bits(instr, simm19_start, simm19_end);
    long loc = state->pc + sign_extend(simm19, 19) * clock_skip;
    state->reg[rt] = get_at_mem(mem, loc);
  }
  return 0;
}