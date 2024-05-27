#include "parser.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "symbol_table.h"

char **split_to_tokens(const char *str, int *num_tokens, const char *delims) {
  int capacity = 1;
  int count = 0;
  char **tokens = (char **)malloc(sizeof(char *));

  if (tokens == NULL) {
    fprintf(stderr, "Memory allocation failed\n");
    exit(EXIT_FAILURE);
  }

  char *token = strtok((char *)str, delims);
  while (token != NULL) {
    tokens[count] = strdup(token);
    count++;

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

// uh oh. case doesnt work like this! gotta rethink :(
void parse_line(char **tokens, int num_tokens, int curr_addr, SymbolTable_t *table) {
  // switch (HASH(tokens[0], strlen(tokens[0]))) {
    // case H1("a", 0, 0, 3):
      // case HASH("sub"):
      // case HASH("cmp"):
      // case HASH("cmn"):
      // case HASH("neg"):
      // case HASH("negs"):
      // case HASH("and"):  // hlt
      // case HASH("ands"):
      // case HASH("bic"):
      // case HASH("bics"):
      // case HASH("eor"):
      // case HASH("eon"):
      // case HASH("orn"):
      // case HASH("tst"):
      // case HASH("nvm"):
      // case HASH("mov"):
      // case HASH("movn"):
      // case HASH("movk"):
      // case HASH("movz"):
      // case HASH("madd"):
      // case HASH("msub"):
      // case HASH("mul"):
      // case HASH("mneg"):
      // case HASH("b"):
      // case HASH("br"):
      // case HASH("b."):  // looks wrong
      // case HASH("ldr"):
      // case HASH("str"):
      // handle .int elsewhere
  // }
}

void parse(char *assembly, instr_t *instrs, int *instrs_count) {
  int num_lines;
  char **lines = split_to_tokens(assembly, &num_lines, "\n");

  // Pass 1 : Build symbol table.
  char labels[num_lines];
  SymbolTable_t *table = create_symbol_table();
  for (int i = 0; i < num_lines; i++) {
    if ((labels[i] = is_label(lines[i]))) {
      add_symbol(table, lines[i], i + 1);
    }
  }

  int curr_addr;
  for (int i = 0; i < num_lines; i++) {
    if (!labels[i]) {
      int num_tokens;
      char **tokens = split_to_tokens(lines[i], &num_tokens, ", ");
      parse_line(tokens, num_tokens, curr_addr++, table);
    }
  }

  free_tokens(lines, num_lines);
}