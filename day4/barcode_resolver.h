#pragma once

#include <ctype.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

constexpr unsigned char characters[] = {'r', 'o', 'y', 'g', 'b', 'v'};
constexpr int num_characters = 6;

static inline bool test_instructions(const char *input,
                                     const char *instructions) {
  const char *current_barcode = input;
  const char *current_instruction = instructions;
  while (current_barcode != NULL && *current_barcode != '\0' &&
         !isspace(*current_barcode)) {
    if (*current_barcode != '?' && *current_barcode != *current_instruction) {
      return false;
    }

    current_barcode++;
    current_instruction++;
    // loop back to beginning of instructions when we hit the end
    if (*current_instruction == '\0')
      current_instruction = instructions;
  }
  return true;
}

static inline unsigned int
find_optimal_instructions(const char *barcode, size_t max_instruction_length,
                          char *instructions_out) {
  size_t num_instructions = 1;
  size_t num_combinations = 1;
  printf("finding solutions:\n");
  for (; num_instructions <= max_instruction_length; num_instructions++) {
    printf("%zu\n", num_instructions);

    instructions_out[num_instructions] = '\0';
    num_combinations *= num_characters;

    for (size_t n = 0; n < num_combinations; n++) {
      size_t value = n;

      for (size_t i = num_instructions; i > 0; i--) {
        instructions_out[i - 1] = characters[value % num_characters];
        value /= num_characters;
      }

      if (test_instructions(barcode, instructions_out)) {
        return num_instructions;
      }
    }
  }

  return 0;
}
