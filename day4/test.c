#include "barcode_resolver.h"
#include <stdio.h>
#include <string.h>

typedef struct {
  const char *barcode;
  const char *instructions;
  const char *expected_output;
} resolver_test_case_t;

static resolver_test_case_t resolver_test_cases[] = {
    {"rgbrgbrgbr", "rgb", "rgbrgbrgbr"},
    {"o??v???y", "ovyvo", "ovyvoovy"},
    {"??bg?v??", "bvbg", "bvbgbvbg"},
    {"??b?????", "b", "bbbbbbbb"},
};

typedef struct {
  const char *barcode;
  unsigned int expected_num_instructions;
  const char *expected_instructions;
  const char *expected_output;
} solver_test_case_t;

static solver_test_case_t solver_test_cases[] = {
    {"rgbrgbrgbr", 3, "rgb", "rgbrgbrgbr"}, {"?rv", 2, "vr", "vrv"},
    {"o??v???y", 5, "oryvr", "oryvrory"},   {"??bg?v??", 4, "rvbg", "rvbgrvbg"},
    {"??b?????", 1, "b", "bbbbbbbb"},       {"???", 1, "r", "rrr"},
};

int main() {
  bool fail;

  size_t num_resolver_test_cases =
      sizeof(resolver_test_cases) / sizeof(resolver_test_case_t);
  for (size_t i = 0; i < num_resolver_test_cases; i++) {
    resolver_test_case_t *test = &resolver_test_cases[i];
    char resolved[max_instruction_length];
    if (!test_instructions(test->barcode, test->instructions, resolved)) {
      fail = true;
      fprintf(stderr, "barcode %s: instructions %s do not match\n",
              test->barcode, test->instructions);
    }
    if (strcmp(test->expected_output, resolved) != 0) {
      fail = true;
      fprintf(stderr, "barcode %s: expected to resolve %s, got %s\n",
              test->barcode, test->expected_output, resolved);
    }
  }

  size_t num_solver_test_cases =
      sizeof(solver_test_cases) / sizeof(solver_test_case_t);
  for (size_t i = 0; i < num_solver_test_cases; i++) {
    solver_test_case_t *test = &solver_test_cases[i];

    char instructions[max_instruction_length];
    char output[max_instruction_length];
    unsigned int num_instructions =
        find_optimal_instructions(test->barcode, instructions, output);
    if (num_instructions != test->expected_num_instructions) {
      fail = true;
      fprintf(stderr, "barcode %s: expected %d instructions, got %d\n",
              test->barcode, test->expected_num_instructions, num_instructions);
    }
    if (strcmp(test->expected_instructions, instructions) != 0) {
      fail = true;
      fprintf(stderr, "barcode %s: expected instructions %s, got %s\n",
              test->barcode, test->expected_instructions, instructions);
    }
    if (strcmp(test->expected_output, output) != 0) {
      fail = true;
      fprintf(stderr, "barcode %s: expected output %s, got %s\n", test->barcode,
              test->expected_output, output);
    }
  }

  return fail ? 1 : 0;
}
