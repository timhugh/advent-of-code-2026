#include "barcode_resolver.h"
#include <stdio.h>
#include <string.h>

typedef struct {
  const char *barcode;
  const char *instructions;
} resolver_test_case_t;

static resolver_test_case_t resolver_test_cases[] = {
    {"rgbrgbrgbr", "rgb"},
    {"o??v???y", "ovyvo"},
    {"??bg?v??", "bvbg"},
    {"??b?????", "b"},
};

static bool test_resolver() {
  bool fail;

  size_t num_resolver_test_cases =
      sizeof(resolver_test_cases) / sizeof(resolver_test_case_t);
  for (size_t i = 0; i < num_resolver_test_cases; i++) {
    resolver_test_case_t *test = &resolver_test_cases[i];
    if (!test_instructions(test->barcode, test->instructions)) {
      fail = true;
      fprintf(stderr, "barcode %s: instructions %s do not match\n",
              test->barcode, test->instructions);
    }
  }

  return fail;
}

typedef struct {
  const char *barcode;
  unsigned int expected_num_instructions;
  const char *expected_instructions;
} solver_test_case_t;

static solver_test_case_t solver_test_cases[] = {
    {"rgbrgbrgbr", 3, "rgb"}, {"?rv", 2, "vr"},     {"o??v???y", 5, "oryvr"},
    {"??bg?v??", 4, "rvbg"},  {"??b?????", 1, "b"}, {"???", 1, "r"},
};

static bool test_solver() {
  bool fail;

  size_t num_solver_test_cases =
      sizeof(solver_test_cases) / sizeof(solver_test_case_t);
  for (size_t i = 0; i < num_solver_test_cases; i++) {
    solver_test_case_t *test = &solver_test_cases[i];

    char instructions[16];
    unsigned int num_instructions =
        find_optimal_instructions(test->barcode, 16, instructions);
    if (num_instructions != test->expected_num_instructions) {
      fail = true;
      fprintf(stderr, "barcode %s: expected %d instructions, got %d\n",
              test->barcode, test->expected_num_instructions, num_instructions);
      continue;
    }
    if (strcmp(test->expected_instructions, instructions) != 0) {
      fail = true;
      fprintf(stderr, "barcode %s: expected instructions %s, got %s\n",
              test->barcode, test->expected_instructions, instructions);
    }
  }

  return fail;
}

int main() {
  bool fail;

  fail |= test_resolver();
  fail |= test_solver();

  return fail ? 1 : 0;
}
