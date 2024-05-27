#include "parser.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "symbol_table.h"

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

void parse_line(char **tokens, int num_tokens, int curr_addr, SymbolTable_t *table) {
  switch (HASH(tokens[0])) {
    case ADD_H:
      printf("ADD\n");
      // handle ADD
      break;
    case ADDS_H:
      printf("ADDS\n");
      // handle ADDS
      break;
    case SUB_H:
      printf("SUB\n");
      // handle SUB
      break;
    case SUBS_H:
      printf("SUBS\n");
      // handle SUBS
      break;
    case CMP_H:
      printf("CMP\n");
      // handle CMP
      break;
    case CMN_H:
      printf("CMN\n");
      // handle CMN
      break;
    case NEG_H:
      printf("NEG\n");
      // handle NEG
      break;
    case NEGS_H:
      printf("NEGS\n");
      // handle NEGS
      break;
    case AND_H:
      printf("AND\n");
      // handle AND
      break;
    case ANDS_H:
      printf("ANDS\n");
      // handle ANDS
      break;
    case BIC_H:
      printf("BIC\n");
      // handle BIC
      break;
    case BICS_H:
      printf("BICS\n");
      // handle BICS
      break;
    case EOR_H:
      printf("EOR\n");
      // handle EOR
      break;
    case ORR_H:
      printf("ORR\n");
      // handle ORR
      break;
    case EON_H:
      printf("EON\n");
      // handle EON
      break;
    case ORN_H:
      printf("ORN\n");
      // handle ORN
      break;
    case TST_H:
      printf("TST\n");
      // handle TST
      break;
    case MOVK_H:
      printf("MOVK\n");
      // handle MOVK
      break;
    case MOVN_H:
      printf("MOVN\n");
      // handle MOVN
      break;
    case MOVZ_H:
      printf("MOVZ\n");
      // handle MOVZ
      break;
    case MOV_H:
      printf("MOV\n");
      // handle MOV
      break;
    case MVN_H:
      printf("MVN\n");
      // handle MVN
      break;
    case MADD_H:
      printf("MADD\n");
      // handle MADD
      break;
    case MSUB_H:
      printf("MSUB\n");
      // handle MSUB
      break;
    case MUL_H:
      printf("MUL\n");
      // handle MUL
      break;
    case MNEG_H:
      printf("MNEG\n");
      // handle MNEG
      break;
    case B_H:
      printf("B\n");
      // handle B
      break;
    case BCOND_H:
      printf("BCOND\n");
      // handle BCOND
      break;
    case BR_H:
      printf("BR\n");
      // handle BR
      break;
    case STR_H:
      printf("STR\n");
      // handle STR
      break;
    case LDR_H:
      printf("LDR\n");
      // handle LDR
      break;
    case SPECIAL_H:
      printf(".%s\n", tokens[1]);
      // handle SPECIAL
      break;
    default:
      fprintf(stderr, "Invalid instruction: %s\n", tokens[0]);
  }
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
      parse_line(tokens, num_tokens, curr_addr++, table);
      free_tokens(tokens, num_tokens);
    }
  }

  free_tokens(lines, num_lines);
}