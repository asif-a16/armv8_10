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

#define H1(s, i, x) (x * 65599u + (unsigned char)s[(i) < strlen(s) ? strlen(s) - 1 - (i) : strlen(s)])
#define H4(s, i, x) H1(s, i, H1(s, i + 1, H1(s, i + 2, H1(s, i + 3, x))))
#define H16(s, i, x) H4(s, i, H4(s, i + 4, H4(s, i + 8, H4(s, i + 12, x))))
#define H64(s, i, x) H16(s, i, H16(s, i + 16, H16(s, i + 32, H16(s, i + 48, x))))
#define H256(s, i, x) H64(s, i, H64(s, i + 64, H64(s, i + 128, H64(s, i + 192, x))))
#define HASH(s) ((unsigned int)(H256(s, 0, 0) ^ (H256(s, 0, 0) >> 16)))

#define ADD_H 0x3027c8c6
#define ADDS_H 0xd2b7ed65
#define SUB_H 0x39162d36
#define SUBS_H 0x208ed4dd
#define CMP_H 0x312d2b0b
#define CMN_H 0x312d2b09
#define NEG_H 0x368ff43f
#define NEGS_H 0x3010d9d3
#define AND_H 0x3031cb66
#define ANDS_H 0xd7a30d7f
#define BIC_H 0x30ab3937
#define BICS_H 0x3b35e64
#define EOR_H 0x322b0b83
#define ORR_H 0x371ae275
#define EON_H 0x322b0b8f
#define ORN_H 0x371ae271
#define TST_H 0x39921aa7
#define MOVK_H 0x685b132
#define MOVN_H 0x685b13f
#define MOVZ_H 0x685b143
#define MOV_H 0x361b83af
#define MVN_H 0x36228147
#define MADD_H 0xff8e25ba
#define MSUB_H 0x87cfd0f
#define MUL_H 0x36218105
#define MNEG_H 0x5f6a1f5
#define B_H 0x62
#define BCOND_H 0x62182e
#define BR_H 0x6218f2
#define STR_H 0x39152ae4
#define LDR_H 0x359296e8
#define SPECIAL_H 0x2e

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

// TODO: Delete! This is just for debugging purposes.
char *mnem_to_string(mnemonic_t type) {
  switch (type) {
    case ADD:
      return "ADD";
    case ADDS:
      return "ADDS";
    case SUB:
      return "SUB";
    case SUBS:
      return "SUBS";
    case AND:
      return "AND";
    case BIC:
      return "BIC";
    case ORR:
      return "ORR";
    case ORN:
      return "ORN";
    case EOR:
      return "EOR";
    case EON:
      return "EON";
    case ANDS:
      return "ANDS";
    case BICS:
      return "BICS";
    case MOVN:
      return "MOVN";
    case MOVZ:
      return "MOVZ";
    case MOVK:
      return "MOVK";
    case MADD:
      return "MADD";
    case MSUB:
      return "MSUB";
    case B:
      return "B";
    case BCOND:
      return "BCOND";
    case BR:
      return "BR";
    case STR:
      return "STR";
    case LDR:
      return "LDR";
  }
  return "SPECIAL";
}

#endif