#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <assert.h>

#include "emulator/execute.h"

static long MEM_SIZE = 2097152;

//allocates file into a memory
char *create_mem(char *filename, int mem_extra) {
  FILE *file = fopen(filename, "r");
  assert(file != NULL);

  MEM_SIZE <<= mem_extra;

  char *mem = (char *)malloc(MEM_SIZE);
  assert(mem != NULL);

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

//processes a line into a better format
void mask_string(const char *input, char mask, char *output) {
  size_t len = strlen(input);
  for (size_t i = 0; i < len; i++) {
    output[i] = mask & 1 << (len - i - 1) ? input[i] : dash_char;
  }
  output[len] = end_str_char;
}

//prints the debug number
void debug_state(FILE *out, state_t state, char *mem) {
  for (int i = 0; i < 31; i++) {
    fprintf(out, "X%02d    = %016lx\n", i, state.reg[i]);
  }
  fprintf(out, "PC     = %016lx\n", state.pc);

  char masked_state[5];
  mask_string("NZCV", state.pstate, masked_state);
  fprintf(out, "PSTATE : %s\n", masked_state);

  fprintf(out, "Non-Zero Memory:\n");
  int *chunked_mem = (int *)mem;
  long size = ((long)MEM_SIZE) / sizeof(int);
  for (int i = 0; i < size; i++) {
    if (chunked_mem[i] != 0) {
      fprintf(out, "0x%08lx : %08x\n", i * sizeof(int), chunked_mem[i]);
    }
  }
}

//reads file and runs everything
int main(int argc, char **argv) {
  // Check args
  if (argc < 2) {
    fprintf(stderr, "Must supply input filename.\n");
    return 1;
  }

  int mem_extra = 0;
  if (argc > 2 && strcmp(argv[2], neg_one_str) == 0) {
    mem_extra = 11;
  }

  // Load instructions into memory
  char *mem;
  if ((mem = (char *)create_mem(argv[1], mem_extra)) == NULL) {
    return 1;
  }

  FILE *output = stdout;
  if (!mem_extra && argc > 2 && (output = fopen(argv[2], "w")) == NULL) {
    fprintf(stderr, "Output filename invalid.\n");
    return 1;
  }
  
  state_t state = execute(mem);
  debug_state(output, state, mem);

  return EXIT_SUCCESS;
}
