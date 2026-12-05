#pragma once

#include <ctype.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static const unsigned char characters[] = {'r', 'o', 'y', 'g', 'b', 'v'};
static const int num_characters = 6;
// arbitrarily chosen and hopefully we never make it that far
static const int max_instruction_length = 16;

static inline bool test_instructions(const char *input,
                                     const char *instructions, char *resolved) {
  const char *current_barcode = input;
  const char *current_instruction = instructions;
  size_t i = 0;
  while (current_barcode != NULL && *current_barcode != '\0' &&
         !isspace(*current_barcode)) {
    if (*current_barcode != '?' && *current_barcode != *current_instruction) {
      return false;
    }

    resolved[i++] = *current_instruction;
    current_barcode++;
    current_instruction++;
    // loop back to beginning of instructions when we hit the end
    if (*current_instruction == '\0')
      current_instruction = instructions;
  }
  resolved[i] = '\0';
  return true;
}

static inline unsigned int find_optimal_instructions(const char *barcode,
                                                     char *instructions_out,
                                                     char *resolved_out) {
  size_t num_instructions = 1;
  size_t num_combinations = 1;
  for (; num_instructions <= max_instruction_length; num_instructions++) {
    instructions_out[num_instructions] = '\0';
    num_combinations *= num_characters;

    for (size_t n = 0; n < num_combinations; n++) {
      size_t value = n;

      for (size_t i = num_instructions; i > 0; i--) {
        instructions_out[i - 1] = characters[value % num_characters];
        value /= num_characters;
      }

      if (test_instructions(barcode, instructions_out, resolved_out)) {
        return num_instructions;
      }
    }
  }

  return 0;
}
