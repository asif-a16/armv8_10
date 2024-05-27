#include "parser.h"

#include <ctype.h>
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
    case INT:
      return "INT";
  }
  return "SPECIAL";
}

char *debug_instr(instr_t instr) {
  char *str = malloc(256);
  if (str == NULL) {
    fprintf(stderr, "Memory allocation failed\n");
    exit(EXIT_FAILURE);
  }

  sprintf(str, "%s\t| sf=%01x | rdest=%02x | rsrc=%02x | rsrc2=%02x | rsrc3=%02x | is_immediate=%01x | imm=%08x |  | shift=%01x | shift_amount=%02x | memory_access=%01x",
          mnem_to_string(instr.type), instr.sf, instr.rdest, instr.rsrc, instr.rsrc2, instr.rsrc3, instr.is_immediate, instr.imm,
          instr.shift, instr.shift_amount, instr.memory_access);
  return str;
}

void remove_trailing_space(char *str) {
  int length = strlen(str);
  int i;
  for (i = length - 1; i >= 0; i--) {
    if (isspace(str[i])) {
      str[i] = '\0';
    } else {
      break;
    }
  }
}

char is_label(char *str) {
  remove_trailing_space(str);
  int len = strlen(str);
  if (str[len - 1] == ':') {
    str[len - 1] = '\0';
    return 1;
  }
  return 0;
}

char is_immediate(char *str) {
  return str[0] == '#';
}

char remove_bracket(char *str) {
  if (str[strlen(str) - 1] == ']') {
    str[strlen(str) - 1] = '\0';
    return 1;
  }
  return 0;
}

char get_register(char *str) {
  if (str[1] == 'z') {
    return 31;
  }
  return atoi(str + 1);
}

int get_imm(char *str) {
  if (str[1] == '-') {
    return atoi(str + 1);
  }
  if (str[2] == 'x') {
    return (int)strtol(str + 3, NULL, 16);
  }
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

condition_t get_condition(char *str) {
  if (strcmp(str, "eq") == 0) {
    return EQ;
  } else if (strcmp(str, "ne") == 0) {
    return NE;
  } else if (strcmp(str, "ge") == 0) {
    return GE;
  } else if (strcmp(str, "lt") == 0) {
    return LT;
  } else if (strcmp(str, "gt") == 0) {
    return GT;
  } else if (strcmp(str, "le") == 0) {
    return LE;
  } else if (strcmp(str, "al") == 0) {
    return AL;
  } else {
    fprintf(stderr, "Invalid condition: %s\n", str);
    exit(EXIT_FAILURE);
  }
}

// Arithmetic & Logic Instructions
void al(instr_t *builder, char *rdest, char *rsrc, char *arg2, char do_shift, int shift, int shift_amount, char **tokens) {
  builder->rdest = get_register(rdest);
  builder->rsrc = get_register(rsrc);
  builder->is_immediate = is_immediate(arg2);
  if (builder->is_immediate) {
    builder->imm = get_imm(arg2);
  } else {
    builder->rsrc2 = get_register(arg2);
  }
  if (do_shift) {
    builder->shift = get_shift(tokens[shift]);
    builder->shift_amount = get_imm(tokens[shift_amount]);
  }
  builder->sf = get_sf(rsrc);
}

// For ADD(S), SUB(S), AND(S), BIC(S), EOR, ORR, EON, ORN
void gen_al(instr_t *builder, char **tokens, int num_tokens) {
  al(builder, tokens[1], tokens[2], tokens[3], num_tokens == 6, 4, 5, tokens);
}

// For CMP, CMN and TST
void cmp(instr_t *builder, char **tokens, int num_tokens) {
  al(builder, "rzr", tokens[1], tokens[2], num_tokens == 5, 3, 4, tokens);
}

// For MOV, MVN, NEG(S)
void neg(instr_t *builder, char **tokens, int num_tokens) {
  al(builder, tokens[1], "rzr", tokens[2], num_tokens == 5, 3, 4, tokens);
}

void mov(instr_t *builder, char **tokens, int num_tokens) {
  al(builder, tokens[1], "rzr", tokens[2], num_tokens == 5, 3, 4, tokens);
  builder->sf = get_sf(tokens[1]);
  builder->shift_amount /= 16;
}

void mul(instr_t *builder, char **tokens, int num_tokens, char has_rsrc3) {
  builder->rdest = get_register(tokens[1]);
  builder->rsrc = get_register(tokens[2]);
  builder->rsrc2 = get_register(tokens[3]);
  builder->rsrc3 = get_register(has_rsrc3 ? tokens[4] : "rzr");
  builder->sf = get_sf(tokens[2]);
}

void mem(instr_t *builder, char **tokens, int num_tokens) {
  builder->rdest = get_register(tokens[1]);
  builder->sf = get_sf(tokens[1]);
  int rem = remove_bracket(tokens[2]);
  printf("REM %d\n", rem);
  builder->rsrc = get_register(tokens[2] + 1);
  printf("Parsing: %s\n", tokens[2] + 1);
  if (rem) {
    if (num_tokens == 4) {
      builder->imm = get_imm(tokens[3]);
      builder->memory_access = POST;
      return;
    }
    builder->memory_access = UNS;
    return;
  }
  remove_bracket(tokens[3]);
  if (is_immediate(tokens[3])) {
    builder->imm = get_imm(tokens[3]);
    if (num_tokens == 4) {
      builder->memory_access = UNS;
      builder->imm /= (builder->sf ? 8 : 4);
      return;
    }
    builder->memory_access = PRE;
  } else {
    builder->rsrc2 = get_register(tokens[3]);
    builder->memory_access = REG;
  }
}

instr_t parse_line(char **tokens, int num_tokens, int curr_addr, SymbolTable_t *table) {
  instr_t builder = {0};

  switch (HASH(tokens[0])) {
    case ADD_H:
      builder.type = ADD;
      gen_al(&builder, tokens, num_tokens);
      break;
    case ADDS_H:
      builder.type = ADDS;
      gen_al(&builder, tokens, num_tokens);
      break;
    case SUB_H:
      builder.type = SUB;
      gen_al(&builder, tokens, num_tokens);
      break;
    case SUBS_H:
      builder.type = SUBS;
      gen_al(&builder, tokens, num_tokens);
      break;
    case CMP_H:
      builder.type = SUBS;
      cmp(&builder, tokens, num_tokens);
      break;
    case CMN_H:
      builder.type = ADDS;
      cmp(&builder, tokens, num_tokens);
      break;
    case NEG_H:
      builder.type = SUB;
      neg(&builder, tokens, num_tokens);
      break;
    case NEGS_H:
      builder.type = SUBS;
      neg(&builder, tokens, num_tokens);
      break;
    case AND_H:
      builder.type = AND;
      gen_al(&builder, tokens, num_tokens);
      break;
    case ANDS_H:
      builder.type = ANDS;
      gen_al(&builder, tokens, num_tokens);
      break;
    case BIC_H:
      builder.type = BIC;
      gen_al(&builder, tokens, num_tokens);
      break;
    case BICS_H:
      builder.type = BICS;
      gen_al(&builder, tokens, num_tokens);
      break;
    case EOR_H:
      builder.type = EOR;
      gen_al(&builder, tokens, num_tokens);
      break;
    case ORR_H:
      builder.type = ORR;
      gen_al(&builder, tokens, num_tokens);
      break;
    case EON_H:
      builder.type = EON;
      gen_al(&builder, tokens, num_tokens);
      break;
    case ORN_H:
      builder.type = ORN;
      gen_al(&builder, tokens, num_tokens);
      break;
    case TST_H:
      builder.type = ANDS;
      cmp(&builder, tokens, num_tokens);
      break;
    case MOVK_H:
      builder.type = MOVK;
      mov(&builder, tokens, num_tokens);
      break;
    case MOVN_H:
      builder.type = MOVN;
      mov(&builder, tokens, num_tokens);
      break;
    case MOVZ_H:
      builder.type = MOVZ;
      mov(&builder, tokens, num_tokens);
      break;
    case MOV_H:
      builder.type = ORR;
      neg(&builder, tokens, num_tokens);
      break;
    case MVN_H:
      builder.type = ORN;
      neg(&builder, tokens, num_tokens);
      break;
    case MADD_H:
      builder.type = MADD;
      mul(&builder, tokens, num_tokens, 1);
      break;
    case MSUB_H:
      builder.type = MSUB;
      mul(&builder, tokens, num_tokens, 1);
      break;
    case MUL_H:
      builder.type = MADD;
      mul(&builder, tokens, num_tokens, 0);
      break;
    case MNEG_H:
      builder.type = MSUB;
      mul(&builder, tokens, num_tokens, 0);
      break;
    case B_H:
      builder.type = B;
      builder.imm = lookup_symbol(table, tokens[1])->address - curr_addr - 1;
      break;
    case BCOND_H:
      builder.type = BCOND;
      builder.imm = lookup_symbol(table, tokens[2])->address - curr_addr - 1;
      builder.cond = get_condition(tokens[1]);
      break;
    case BR_H:
      builder.type = BR;
      builder.rsrc = get_register(tokens[1]);
      break;
    case STR_H:
      builder.type = STR;
      mem(&builder, tokens, num_tokens);
      break;
    case LDR_H:
      builder.type = LDR;
      if (tokens[2][0] == '[') {
        mem(&builder, tokens, num_tokens);
        break;
      }
      builder.rdest = get_register(tokens[1]);
      builder.imm = lookup_symbol(table, tokens[2])->address - curr_addr - 1;
      builder.sf = get_sf(tokens[1]);
      builder.memory_access = LIT;
      break;
    case SPECIAL_H:
      builder.type = INT;
      if (tokens[2][1] == 'x') {
        builder.special = (int)strtol(tokens[2] + 2, NULL, 16);
        break;
      }
      builder.special = atoi(tokens[2]);
      break;
    default:
      fprintf(stderr, "Invalid instruction: %s\n", tokens[0]);
      exit(EXIT_FAILURE);
  }

  return builder;
}

void parse(char *assembly, instr_t **instrs, int *instrs_count) {
  int num_lines;
  char **lines = split_to_tokens(assembly, &num_lines, "\n", 0);

  // Pass 1 : Build symbol table.
  char labels[num_lines];
  SymbolTable_t *table = create_symbol_table();
  int pos = 0;
  for (int i = 0; i < num_lines; i++) {
    if ((labels[i] = is_label(lines[i]))) {
      add_symbol(table, lines[i], pos + 1);
    } else {
      pos++;
    }
  }

  // Pass 2 : Parse instructions.
  int alloc_size = 1;
  *instrs = malloc(alloc_size * sizeof(instr_t));
  if (*instrs == NULL) {
    fprintf(stderr, "Memory allocation failed\n");
    exit(EXIT_FAILURE);
  }

  *instrs_count = 0;
  int curr_addr;
  for (int i = 0; i < num_lines; i++) {
    if (!labels[i]) {
      int num_tokens;
      char **tokens = split_to_tokens(lines[i], &num_tokens, ", ", 1);

      instr_t instr = parse_line(tokens, num_tokens, curr_addr++, table);

      if (*instrs_count >= alloc_size) {
        alloc_size *= 2;
        *instrs = realloc(*instrs, alloc_size * sizeof(instr_t));
        if (*instrs == NULL) {
          fprintf(stderr, "Memory reallocation failed\n");
          exit(EXIT_FAILURE);
        }
      }
      (*instrs)[(*instrs_count)++] = instr;

      free_tokens(tokens, num_tokens);
    }
  }
  free_SymbolTable(table);
  free_tokens(lines, num_lines);
}