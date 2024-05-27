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
  if (instrs == NULL) {
    fprintf(stderr, "Memory allocation failed\n");
    return EXIT_FAILURE;
  }
  int instr_count = 0;
  parse(input_str, instrs, &instr_count);

  int output[instr_count];
  assemble(instrs, instr_count, output);

  // Print binary 32 bit instr
  for (int i = 0; i < instr_count; i++) {
    printf("%08x\n", output[i]);
  }

  return EXIT_SUCCESS;
}
