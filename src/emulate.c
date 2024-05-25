#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include "emulate.h"
#include "dec_exe.c"

#define MEM_SIZE 2*2^20

char *create_mem(char *filename) {
  FILE *file;
  if ((file = fopen(filename, "r")) == NULL) {
    fprintf(stderr, "File not found: %s\n", filename);
    return NULL;
  }

  char *mem = (char *)malloc(MEM_SIZE * sizeof(char));
  if (mem == NULL) {
    fprintf(stderr, "Memory allocation failed\n");
    fclose(file);
    return NULL;
  }

  fseek(file, 0, SEEK_SET);
  if (fread(mem, sizeof(char), MEM_SIZE, file) == 0) {
    fprintf(stderr, "Failed to read file\n");
    fclose(file);
    free(mem);
    return NULL;
  }

  fclose(file);
  return mem;
}

void mask_string(const char *input, char mask, char *output) {
  size_t len = strlen(input);
  for (size_t i = 0; i < len; i++) {
    output[i] = mask & 1 << i ? input[i] : '-';
  }
  output[len] = '\0';
}

void debug_state(FILE* out, state_t state, char *mem) {
  for(int i = 0; i < 31; i++) {
    fprintf(out, "X%02d\t= %016lx\n", i, state.reg[i]);
  }
  fprintf(out, "PC\t= %016lx\n", state.pc);

  char masked_state[5];
  mask_string("NZCV", state.pstate, masked_state);
  fprintf(out, "PSTATE\t: %s\n", masked_state);

  fprintf(out, "Non-zero memory:\n");
  int *chunked_mem = (int *) mem;
  size_t size = ((size_t) MEM_SIZE) / sizeof(int);
  for (int i = 0; i < size; i++) {
    if (chunked_mem[i] != 0) {
      fprintf(out, "0x%08lx: %08x\n", i * sizeof(int), chunked_mem[i]);
    }
  }
}

int main(int argc, char **argv) {

  // Check args
  if (argc < 2) {
    fprintf(stderr, "Must supply input filename.\n");
    return 1;
  }

  // Load instructions into memory
  char *mem;
  if ((mem = (char *)create_mem(argv[1])) == NULL) {
    return 1;
  }

  FILE *output = stdout;
  if (argc > 2 && (output = fopen(argv[2], "w")) == NULL) {
    fprintf(stderr, "Output filename invalid.\n");
    return 1;
  }

  state_t state = {
    .reg = {1, 2, 3, 4, 5, 6},
    .pc = 12,
    .pstate = 0xd
  }; 

  debug_state(output, state, mem);

  return EXIT_SUCCESS;
}
