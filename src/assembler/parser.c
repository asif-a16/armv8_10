#include "parser.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "symbol_table.h"

char *debug_instr(instr_t instr) {
  char *str = malloc(256);
  if (str == NULL) {
    fprintf(stderr, "Memory allocation failed\n");
    exit(EXIT_FAILURE);
  }
  int len = 0;

  switch (instr.type) {
    case ADD:
      len += sprintf(str, "ADD");
      break;
    case ADDS:
      len += sprintf(str, "ADDS");
      break;
    case SUB:
      len += sprintf(str, "SUB");
      break;
    case SUBS:
      len += sprintf(str, "SUBS");
      break;
    case AND:
      len += sprintf(str, "AND");
      break;
    case ANDS:
      len += sprintf(str, "ANDS");
      break;
    case BIC:
      len += sprintf(str, "BIC");
      break;
    case BICS:
      len += sprintf(str, "BICS");
      break;
    case EOR:
      len += sprintf(str, "EOR");
      break;
    case ORR:
      len += sprintf(str, "ORR");
      break;
    case EON:
      len += sprintf(str, "EON");
      break;
    case ORN:
      len += sprintf(str, "ORN");
      break;
    case MOVK:
      len += sprintf(str, "MOVK");
      break;
    case MOVN:
      len += sprintf(str, "MOVN");
      break;
    case MOVZ:
      len += sprintf(str, "MOVZ");
      break;
    case MADD:
      len += sprintf(str, "MADD");
      break;
    case MSUB:
      len += sprintf(str, "MSUB");
      break;
    case B:
      len += sprintf(str, "B");
      break;
    case BCOND:
      len += sprintf(str, "BCOND");
      break;
    case BR:
      len += sprintf(str, "BR");
      break;
    case STR:
      len += sprintf(str, "STR");
      break;
    case LDR:
      len += sprintf(str, "LDR");
      break;
  }

  len += sprintf(str + len, ", ");
  // Add all other properties of the instruction here.
  len += sprintf(str + len, "sf=%d, rdest=%d, rsrc=%d, rsrc2=%d, rsrc3=%d, is_immediate=%d, imm=%d, imm2=%d, shift=%d, shift_amount=%d, memory_access=%d",
                 instr.sf, instr.rdest, instr.rsrc, instr.rsrc2, instr.rsrc3, instr.is_immediate, instr.imm, instr.imm2, instr.shift, instr.shift_amount, instr.memory_access);
  return str;
}

char **split_to_tokens(const char *str, int *num_tokens, const char *delims, char split_dots) {
  int capacity = 1;
  int count = 0;
  char **tokens = (char **)malloc(sizeof(char *));

  if (tokens == NULL) {
    fprintf(stderr, "Memory allocation failed\n");
    exit(EXIT_FAILURE);
  }

  char *token = strtok((char *)str, delims);
  while (token != NULL) {
    if (split_dots) {
      char *dot_ptr = token;
      while ((dot_ptr = strchr(dot_ptr, '.')) != NULL) {
        char temp[256];
        strncpy(temp, token, dot_ptr - token + 1);
        temp[dot_ptr - token + 1] = '\0';
        tokens[count] = strdup(temp);
        count++;
        token = dot_ptr + 1;
        dot_ptr++;
      }
    }

    if (*token != '\0') {
      tokens[count] = strdup(token);
      count++;
    }

    if (count >= capacity) {
      capacity *= 2;
      tokens = realloc(tokens, capacity * sizeof(char *));
      if (tokens == NULL) {
        fprintf(stderr, "Memory reallocation failed\n");
        exit(EXIT_FAILURE);
      }
    }
    token = strtok(NULL, delims);
  }

  *num_tokens = count;
  return tokens;
}

void free_tokens(char **tokens, int num_tokens) {
  for (int i = 0; i < num_tokens; i++) {
    free(tokens[i]);
  }
  free(tokens);
}

char is_label(char *str) {
  return str[strlen(str) - 1] == ':';
}

instr_t parse_line(char **tokens, int num_tokens, int curr_addr, SymbolTable_t *table) {
  instr_t builder = {0};

  switch (HASH(tokens[0])) {
    case ADD_H:
      builder.type = ADD;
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
      // handle SUBS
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