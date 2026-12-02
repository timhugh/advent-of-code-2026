#include "program.h"
#include <stdio.h>

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "first argument must be a path to robot program file\n");
    return 1;
  }

  const char *program_path = argv[1];
  const char *program = read_file(program_path);
  if (!program) {
    fprintf(stderr, "failed to read program %s", program_path);
    return 1;
  }

  int result = run_program(program);
  printf("Completed %s. Total distance traveled: %d\n", program_path, result);
}
