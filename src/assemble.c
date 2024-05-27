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

  instr_t *instrs = NULL;
  int instr_count = 0;
  parse(input_str, &instrs, &instr_count);

  int output[instr_count];
  assemble(instrs, instr_count, output);

  free(instrs);
  free(input_str); //i hope this doest destroy everything


  // Print binary to stdout
  for (int i = 0; i < instr_count; i++) {
    printf("%08x\n", output[i]);
  }

  FILE *output_file = fopen(argv[2], "wb");
  if (output_file == NULL) {
    fprintf(stderr, "Could not open file %s\n", argv[2]);
    return EXIT_FAILURE;
  }
  fwrite(output, sizeof(int), instr_count, output_file);
  fclose(output_file);

  return EXIT_SUCCESS;
}
