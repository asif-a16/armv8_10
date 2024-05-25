#include "sdt.h"
#include "utils.h"

long get_at_mem(char *mem, long loc, char sf) {
    if (sf) {
        return *((int *)(mem + loc));
    } else {
        return *((long *)(mem + loc));
    }
}

void put_to_mem(char *mem, long loc, state_t *state, int rt) {
    long *slot = (long *)(mem + loc);
    *slot = state->reg[rt];
}

char sdt(int instr, state_t *state, char *mem) {
    char sf = (instr >> 30) & 1;
    int rt = select_bits(instr, 0, 4);

    if (instr & 1 << 31) {
        // Single Data Transfer
        char load = (instr >> 22) & 1;
        long xn = state->reg[select_bits(instr, 5, 9)];
        long loc;
        if (instr & 1 << 24) {
            // Unsigned Offset
            loc = xn + select_bits(instr, 10, 21) * (sf ? 4 : 8);
        } else {
            if (instr & 1 << 21) {
                // Register Offset 
                loc = xn + state->reg[select_bits(instr, 16, 20)];
            } else {
                // IMPORTANT! I am adding it before applying the actual load / store here.
                // This is not what it says in the spec, but I dont think it matters. I may be wrong - tom.
                int simm9 = select_bits(instr, 12, 20);
                state->reg[select_bits(instr, 5, 9)] += simm9;
                if (instr & 1 << 11) {
                    // Pre-Index
                    loc = xn + simm9;
                } else {
                    // Post Index
                    loc = xn;
                }
            }
        }
        if (load) {
            state->reg[rt] = get_at_mem(mem, loc, sf);
        } else {
            put_to_mem(mem, loc, state, rt);
        }
    } else {
        // Load Literal
        long loc = state->pc + select_bits(instr, 23, 5) * 4;
        state->reg[rt] = get_at_mem(mem, loc, sf);
    }
    return 1;
}