#include "parser.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "symbol_table.h"
#include "tokenizer.h"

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

char *debug_instr(instr_t instr) {
  char *str = malloc(256);
  if (str == NULL) {
    fprintf(stderr, "Memory allocation failed\n");
    exit(EXIT_FAILURE);
  }

  sprintf(str, "%s\t| sf=%01x | rdest=%02x | rsrc=%02x | rsrc2=%02x | rsrc3=%02x | is_immediate=%01x | imm=%08x | imm2=%04x | shift=%01x | shift_amount=%02x | memory_access=%01x",
          mnem_to_string(instr.type), instr.sf, instr.rdest, instr.rsrc, instr.rsrc2, instr.rsrc3, instr.is_immediate, instr.imm, instr.imm2,
          instr.shift, instr.shift_amount, instr.memory_access);
  return str;
}

char is_label(char *str) {
  return str[strlen(str) - 1] == ':';
}

char is_immediate(char *str) {
  return str[0] == '#';
}

char get_register(char *str) {
  return atoi(str + 1);
}

int get_imm(char *str) {
  return atoi(str + 1);
}

char get_sf(char *str) {
  return str[0] == 'x';
}

// TODO: Hash and switch
shift_t get_shift(char *str) {
  if (strcmp(str, "lsl") == 0) {
    return LSL;
  } else if (strcmp(str, "lsr") == 0) {
    return LSR;
  } else if (strcmp(str, "asr") == 0) {
    return ASR;
  } else if (strcmp(str, "ror") == 0) {
    return ROR;
  } else {
    fprintf(stderr, "Invalid shift: %s\n", str);
    exit(EXIT_FAILURE);
  }
}

instr_t parse_line(char **tokens, int num_tokens, int curr_addr, SymbolTable_t *table) {
  instr_t builder = {0};

  switch (HASH(tokens[0])) {
    case ADD_H:
      builder.type = ADD;
      builder.rdest = get_register(tokens[1]);
      builder.rsrc = get_register(tokens[2]);
      builder.is_immediate = is_immediate(tokens[3]);
      if (builder.is_immediate) {
        builder.imm = get_imm(tokens[3]);
      } else {
        builder.rsrc2 = get_register(tokens[3]);
      }
      if (num_tokens == 6) {
        builder.shift = get_shift(tokens[4]);
        builder.shift_amount = get_imm(tokens[5]);
      }
      builder.sf = get_sf(tokens[1]);
      break;
    case ADDS_H:
      builder.type = ADDS;
      break;
    case SUB_H:
      builder.type = SUB;
      // handle SUB
      break;
    case SUBS_H:
      builder.type = SUBS;
      builder.rdest = get_register(tokens[1]);
      builder.rsrc = get_register(tokens[2]);
      builder.is_immediate = is_immediate(tokens[3]);
      if (builder.is_immediate) {
        builder.imm = get_imm(tokens[3]);
      } else {
        builder.rsrc2 = get_register(tokens[3]);
      }
      if (num_tokens == 6) {
        builder.shift = get_shift(tokens[4]);
        builder.shift_amount = get_imm(tokens[5]);
      }
      builder.sf = get_sf(tokens[1]);
      break;
    case CMP_H:
      builder.type = SUBS;
      // handle CMP
      break;
    case CMN_H:
      builder.type = ADDS;
      // handle CMN
      break;
    case NEG_H:
      builder.type = SUB;
      // handle NEG
      break;
    case NEGS_H:
      builder.type = SUBS;
      // handle NEGS
      break;
    case AND_H:
      builder.type = AND;
      // handle AND
      break;
    case ANDS_H:
      builder.type = ANDS;
      // handle ANDS
      break;
    case BIC_H:
      builder.type = BIC;
      // handle BIC
      break;
    case BICS_H:
      builder.type = BICS;
      // handle BICS
      break;
    case EOR_H:
      builder.type = EOR;
      // handle EOR
      break;
    case ORR_H:
      builder.type = ORR;
      // handle ORR
      break;
    case EON_H:
      builder.type = EON;
      // handle EON
      break;
    case ORN_H:
      builder.type = ORN;
      // handle ORN
      break;
    case TST_H:
      builder.type = ANDS;
      // handle TST
      break;
    case MOVK_H:
      builder.type = MOVK;
      // handle MOVK
      break;
    case MOVN_H:
      builder.type = MOVN;
      // handle MOVN
      break;
    case MOVZ_H:
      builder.type = MOVZ;
      // handle MOVZ
      break;
    case MOV_H:
      builder.type = ORR;
      // handle MOV
      break;
    case MVN_H:
      builder.type = ORN;
      // handle MVN
      break;
    case MADD_H:
      builder.type = MADD;
      // handle MADD
      break;
    case MSUB_H:
      builder.type = MSUB;
      // handle MSUB
      break;
    case MUL_H:
      builder.type = MADD;
      // handle MUL
      break;
    case MNEG_H:
      builder.type = MSUB;
      // handle MNEG
      break;
    case B_H:
      builder.type = B;
      // handle B
      break;
    case BCOND_H:
      builder.type = BCOND;
      // handle BCOND
      break;
    case BR_H:
      builder.type = BR;
      // handle BR
      break;
    case STR_H:
      builder.type = STR;
      // handle STR
      break;
    case LDR_H:
      builder.type = LDR;
      // handle LDR
      break;
    case SPECIAL_H:
      //  handle SPECIAL
      break;
    default:
      fprintf(stderr, "Invalid instruction: %s\n", tokens[0]);
      exit(EXIT_FAILURE);
  }

  return builder;
}

void parse(char *assembly, instr_t *instrs, int *instrs_count) {
  int num_lines;
  char **lines = split_to_tokens(assembly, &num_lines, "\n", 0);

  // Pass 1 : Build symbol table.
  char labels[num_lines];
  SymbolTable_t *table = create_symbol_table();
  for (int i = 0; i < num_lines; i++) {
    if ((labels[i] = is_label(lines[i]))) {
      add_symbol(table, lines[i], i + 1);
    }
  }

  // Pass 2 : Parse instructions.
  int curr_addr;
  for (int i = 0; i < num_lines; i++) {
    if (!labels[i]) {
      int num_tokens;
      char **tokens = split_to_tokens(lines[i], &num_tokens, ", ", 1);
      instr_t instr = parse_line(tokens, num_tokens, curr_addr++, table);

      instrs = realloc(instrs, (*instrs_count + 2) * sizeof(instr_t));
      if (instrs == NULL) {
        fprintf(stderr, "Memory reallocation failed\n");
        exit(EXIT_FAILURE);
      }
      instrs[(*instrs_count)++] = instr;

      free_tokens(tokens, num_tokens);
    }
  }

  for (int i = 0; i < *instrs_count; i++) {
    printf("%s\n", debug_instr(instrs[i]));
  }

  free_tokens(lines, num_lines);
}