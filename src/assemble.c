#include <stdio.h>
#include <stdlib.h>

#include "assembler/assembler.h"
#include "assembler/parser.h"

int main(int argc, char **argv) {
  if (argc != 3) {
    fprintf(stderr, "Wrong number of args!\n");
    return EXIT_FAILURE;
  }

  FILE *input = fopen(argv[1], "r");
  if (input == NULL) {
    fprintf(stderr, "Could not open file %s\n", argv[1]);
    return EXIT_FAILURE;
  }

  fseek(input, 0, SEEK_END);
  long input_size = ftell(input);
  fseek(input, 0, SEEK_SET);
  char *input_str = malloc(input_size + 1);
  fread(input_str, 1, input_size, input);
  input_str[input_size] = '\0';
  fclose(input);

  instr_t *instrs = malloc(sizeof(instr_t));
  int *instr_count = malloc(sizeof(int));
  parse(input_str, instrs, instr_count);

  return EXIT_SUCCESS;
}
