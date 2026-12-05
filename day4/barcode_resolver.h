#pragma once

#include <ctype.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

constexpr unsigned char characters[] = {'r', 'o', 'y', 'g', 'b', 'v'};
constexpr unsigned char character_indices[CHAR_MAX + 1] = {
    ['r'] = 0, ['o'] = 1, ['y'] = 2, ['g'] = 3, ['b'] = 4, ['v'] = 5,
};
constexpr int num_characters = 6;

static inline bool test_length(const char *barcode, size_t length) {
  // fill the potential instruction space with null terminators plus one
  // additional for the last terminator
  char instructions_out[length + 1];
  for (size_t i = 0; i <= length; i++) {
    instructions_out[i] = '\0';
  }

  size_t positions_assigned = 0;

  // iterate over the barcode and the instructions together backfilling known
  // characters into the solution until we encounter a conflict
  const char *current_barcode = barcode;
  while (*current_barcode != '\0') {
    // skip over unknown characters -- they don't influence the solution
    if (*current_barcode == '?') {
      current_barcode++;
      continue;
    }

    size_t barcode_idx = current_barcode - barcode;
    size_t instruction_idx = barcode_idx % length;

    if (instructions_out[instruction_idx] == '\0') {
      // if there's no character in the solution yet, put the current barcode
      // character in that position
      instructions_out[instruction_idx] = *current_barcode;
      positions_assigned++;
    } else if (instructions_out[instruction_idx] != *current_barcode) {
      // if there's already a character in the instruction and it doesn't match,
      // then this length doesn't work
      return false;
    }

    current_barcode++;
  }

  return true;
}

static inline unsigned int
find_optimal_instructions(const char *barcode, size_t max_instruction_length) {
  for (size_t instruction_len = 1; instruction_len < max_instruction_length;
       instruction_len++) {
    printf("testing length %zu\n", instruction_len);
    if (test_length(barcode, instruction_len)) {
      return instruction_len;
    }
  }

  return 0;
}
