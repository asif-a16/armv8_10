#ifndef PARSER_H
#define PARSER_H

#include "symbol_table.h"

#define SELECT 0x60
#define M 0x10
#define OPR 0x08
#define OPCODE 0x06
#define N 0x01

/*
 * How do the mnemonic values work??
 * A mnemonic value is stored in a single byte.
 * 6 - 5: SELECT BITS
 *      00: Arithmetic / Logic
 *      01: Multiplication
 *      10: Memory Access
 *      11: Branching
 *
 * 4: M BIT
 *      - Picks between Arithmetic (0) & Mov instructions (1).      -> OPI
 *      - Picks between Arithmetic / Logic(0) & Multiplication (1)  -> M
 *      - Picks between Store (0) & Load (1) instructions           -> L
 *
 * 3: OPR BIT
 *      Picks between Arithmetic (1) and Logic (0) instructions.
 *
 * 2 - 1: OPCODE BITS
 *      Define the opcode of the instruction.
 *
 * 0: N BIT
 *      - May negate the operator on a logical operation.   -> N
 *      - Switch between MADD (0) and MSUB (1)              -> X
 */

typedef enum {
  // Arithmetic / Logic
  ADD = 0x08,   // 0001000
  ADDS = 0x0A,  // 0001010
  SUB = 0x0C,   // 0001100
  SUBS = 0x0E,  // 0001110
  AND = 0x00,   // 0000000
  BIC = 0x01,   // 0000001
  ORR = 0x02,   // 0000010
  ORN = 0x03,   // 0000011
  EOR = 0x04,   // 0000100
  EON = 0x05,   // 0000101
  ANDS = 0x06,  // 0000110
  BICS = 0x07,  // 0000111
  MOVN = 0x10,  // 0010000
  MOVZ = 0x14,  // 0010100
  MOVK = 0x16,  // 0010110

  // Multiplication
  MADD = 0x30,  // 0110000
  MSUB = 0x31,  // 0110001

  // Branches
  B = 0x60,      // 1100000
  BCOND = 0x62,  // 1100010
  BR = 0x66,     // 1100110

  // Memory Access
  STR = 0x40,  // 1000000
  LDR = 0x50,  // 1010000

} mnemonic_t;

// NOTE: Order here is important!
typedef enum {
  LSL = 0,
  LSR,
  ASR,
  ROR
} shift_t;

typedef enum {
  REG,
  PRE,
  POST,
  UNS,
  LIT,
} memory_access_t;

typedef enum {
  EQ = 0x0,
  NE = 0x1,
  GE = 0xA,
  LT = 0xB,
  GT = 0xC,
  LE = 0xD,
  AL = 0xE
} condition_t;

typedef struct {
  mnemonic_t type;
  char sf;
  char rdest, rsrc, rsrc2, rsrc3;
  char is_immediate;
  int imm, imm2;
  shift_t shift;
  int shift_amount;
  memory_access_t memory_access;
  condition_t cond;
} instr_t;

void parse(char *assembly, instr_t *instrs, int *instrs_count);

#endif