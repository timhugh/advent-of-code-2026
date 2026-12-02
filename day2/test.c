#include "program.h"
#include <stdio.h>
#include <string.h>

typedef struct {
  char *program;
  bool optimize;
  char *expected_program;
  int expected_distance;
} test_t;

const test_t tests[] = {
    {
        .program = "obbvb",
        .expected_distance = 16,
    },
    {
        .program = "roygbv",
        .expected_distance = 11,
    },
    {
        .program = "vbgyor",
        .expected_distance = 30,
    },
    {
        .program = "vvvvvv",
        .expected_distance = 35,
    },
    {
        .program = "rybryb",
        .optimize = true,
        .expected_program = "rrbbyy",
        .expected_distance = 32,
    },
};

int main() {
  bool fail = false;

  size_t num_tests = sizeof(tests) / sizeof(test_t);
  for (int i = 0; i < num_tests; i++) {
    const test_t *test = &tests[i];

    char *program;
    if (test->optimize) {
      program = optimize_program(test->program);
      if (strcmp(test->expected_program, program) != 0) {
        fail = true;
        fprintf(stderr, "case %d: expected '%s' got '%s'\n", i,
                test->expected_program, program);
        continue;
      }
    } else {
      program = test->program;
    }

    const int distance = run_program(test->program);

    if (distance != test->expected_distance) {
      fail = true;
      fprintf(stderr, "case %d: expected %d got %d\n", i,
              test->expected_distance, distance);
    }
  }

  return fail ? 1 : 0;
}
