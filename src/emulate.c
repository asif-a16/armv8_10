#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/mman.h>

void *create_mem(char *filename) {
  FILE *file;
  if ((file = fopen(filename, "r")) == NULL) {
    fprintf(stderr, "File not found: %s\n", filename);
    return NULL;
  }

  int no = fileno(file);
  off_t length = lseek(no, 0, SEEK_END);
  return mmap(NULL, length, PROT_READ, MAP_PRIVATE, no, 0);
}

int main(int argc, char **argv) {

  // Check args
  if (argc < 2) {
    fprintf(stderr, "Must supply input filename.\n");
    return 1;
  }

  // Load instructions into memory
  void *mem;
  if ((mem = create_mem(argv[1])) == NULL) {
    return 1;
  }

  return EXIT_SUCCESS;
}
