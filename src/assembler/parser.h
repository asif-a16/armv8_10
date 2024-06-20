#ifndef PARSER_H
#define PARSER_H

#include "symbol_table.h"

#define str_end_char  '\0'
#define colon_char    ':'
#define hash_char     '#'
#define right_squ_bra ']'
#define left_squ_bra  '['
#define xsp           "xsp"
#define xp            "xp"
#define z_char        'z'
#define dash          '-'
#define x_char        'x'
#define new_line_char "\n"

#define four          4
#define eight         8
#define sixteen       16
#define thiry_one     31

#define split_tokens  ", \t"

#define lsl           "lsl"
#define lsr           "lsr"
#define asr           "asr"
#define ror           "ror"

#define eq            "eq"
#define ne            "ne"
#define ge            "ge"
#define lt            "lt"
#define gt            "gt"
#define le            "le"
#define al_b          "al"


#define rzr           "rzr"
#define int_str       "int"


//selection specific sections of bits
#define SELECT(x) ((x & 0x60) >> 5)
#define M(x) ((x & 0x10) >> 4)
#define OPR(x) ((x & 0x08) >> 3)
#define OPCODE(x) ((x & 0x06) >> 1)
#define N(x) (x & 0x01)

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

  //.int case
  INT = 0x80,

} mnemonic_t;

//haash function macro
#define H1(s, i, x) (x * 65599u + (unsigned char)s[(i) < strlen(s) ? strlen(s) - 1 - (i) : strlen(s)])
#define H4(s, i, x) H1(s, i, H1(s, i + 1, H1(s, i + 2, H1(s, i + 3, x))))
#define H16(s, i, x) H4(s, i, H4(s, i + 4, H4(s, i + 8, H4(s, i + 12, x))))
#define H64(s, i, x) H16(s, i, H16(s, i + 16, H16(s, i + 32, H16(s, i + 48, x))))
#define H256(s, i, x) H64(s, i, H64(s, i + 64, H64(s, i + 128, H64(s, i + 192, x))))
#define HASH(s) ((unsigned int)(H256(s, 0, 0) ^ (H256(s, 0, 0) >> 16)))

//hashed values of instruction (check parser.c to see meaning)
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
  int imm;
  shift_t shift;
  int shift_amount;
  memory_access_t memory_access;
  condition_t cond;
  int special;
} instr_t;

void parse(char *assembly, instr_t **instrs, int *instrs_count);

char *debug_instr(instr_t instr);

#endif
