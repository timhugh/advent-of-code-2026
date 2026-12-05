#include "barcode_resolver.h"
#include <stdio.h>
#include <string.h>

#define RED "\x1b[31m"
#define GREEN "\x1b[32m"
#define RESET "\x1b[0m"

typedef struct {
  const char *barcode;
  unsigned int expected_num_instructions;
} solver_test_case_t;

static solver_test_case_t solver_test_cases[] = {
    {"rgbrgbrgbr", 3}, {"?rv", 2},      {"o??v???y", 5},
    {"??bg?v??", 4},   {"??b?????", 1}, {"???", 1},
};

int main() {
  bool fail;

  size_t num_solver_test_cases =
      sizeof(solver_test_cases) / sizeof(solver_test_case_t);
  for (size_t i = 0; i < num_solver_test_cases; i++) {
    solver_test_case_t *test = &solver_test_cases[i];

    unsigned int num_instructions =
        find_optimal_instructions(test->barcode, 16);
    if (num_instructions != test->expected_num_instructions) {
      fail = true;
      fprintf(stderr,
              RED "barcode %s: expected %d instructions, got %d\n" RESET,
              test->barcode, test->expected_num_instructions, num_instructions);
      continue;
    }
    fprintf(stdout, GREEN "barcode %s: passed with %u instructions\n" RESET,
            test->barcode, num_instructions);
  }

  return fail ? 1 : 0;
}
