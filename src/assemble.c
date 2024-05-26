#include <stdio.h>
#include <stdlib.h>

#include "assembler/assembler.h"
#include "assembler/parser.h"

int main(int argc, char **argv) {
  if (argc != 3) {
    fprintf(stderr, "Wrong number of args");
  }

  return EXIT_SUCCESS;
}
