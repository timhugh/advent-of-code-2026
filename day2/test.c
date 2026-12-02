#include "program.h"
#include <stdio.h>
#include <stdlib.h>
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
    {
        .program = "vrvbvg",
        .optimize = true,
        .expected_program = "rvvvbg",
        .expected_distance = 33,
    },
    {
        .program = "groovyyoyo",
        .optimize = true,
        .expected_program = "rvgyyyoooo",
        .expected_distance = 55,
    },
    {
        .program = "roygbvroygbvroygbv",
        .optimize = true,
        .expected_program = "rrrvvvbbbgggyyyooo",
        .expected_distance = 103,
    },
};

int main() {
  bool fail = false;

  size_t num_tests = sizeof(tests) / sizeof(test_t);
  for (int i = 0; i < num_tests; i++) {
    const test_t *test = &tests[i];

    char *program;
    if (test->optimize) {
      optimize_program(test->program, &program);
      if (strcmp(test->expected_program, program) != 0) {
        fail = true;
        fprintf(stderr, "case %d: expected '%s' got '%s'\n", i,
                test->expected_program, program);
        continue;
      }
    } else {
      program = test->program;
    }

    const int distance = run_program(program);
    if (test->optimize)
      free(program);

    if (distance != test->expected_distance) {
      fail = true;
      fprintf(stderr, "case %d: expected %d got %d\n", i,
              test->expected_distance, distance);
    }
  }

  return fail ? 1 : 0;
}
