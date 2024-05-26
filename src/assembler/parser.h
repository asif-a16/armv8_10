typedef enum {
  // Data Processing
  ADD = 0,
  ADDS,
  SUB,
  SUBS,
  AND,
  ANDS,
  BIC,
  BICS,
  EOR,
  EON = 0xA,
  ORR = 0xC,
  ORN = 0xE,

  // Mul
  MADD = 0x10,
  MSUB,

  // Movs
  MOVK = 0x20,
  MOVN,
  MOVZ,

  // Branches
  B = 0x30,
  BCOND,
  BR,

  // Memory Access
  STR = 0x40,
  LDR,

} mnemonic_t;

typedef enum {
    LSL, LSR, ROR, ASR
} shift_t;

typedef struct {
    mnemonic_t type;
    char sf;
    char reg1, reg2, reg3, reg4;
    int imm;
    shift_t shift;
    int shift_amount;
    char *label;
} instr_t;

void parse(char *assembly, instr_t *instrs, int *instrs_count);