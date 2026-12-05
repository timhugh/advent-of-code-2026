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
  char instructions_out[length];
  for (size_t i = 0; i <= length; i++) {
    instructions_out[i] = '\0';
  }

  size_t positions_assigned = 0;

  // iterate over the barcode and the instructions together backfilling known
  // characters into the solution until we encounter a conflict
  const char *current_barcode = barcode;
  while (*current_barcode != '\0') {
    if (*current_barcode == '?') {
      current_barcode++;
      continue;
    }

    size_t barcode_idx = current_barcode - barcode;
    size_t instruction_idx = barcode_idx % length;
    printf("barcode i: %zu, instruction i: %zu, current_barcode: %c, "
           "current_instructions: %s\n",
           barcode_idx, instruction_idx, *current_barcode, instructions_out);
    if (instructions_out[instruction_idx] == '\0') {
      printf("position %zu is empty, assigning %c\n", instruction_idx,
             *current_barcode);
      instructions_out[instruction_idx] = *current_barcode;
      positions_assigned++;
    } else if (instructions_out[instruction_idx] != *current_barcode) {
      // if there's already a character in the instruction and it doesn't match,
      // then this length won't work
      printf(
          "mismatch: instructions have %c at %zu and current barcode is %c\n",
          instructions_out[instruction_idx], instruction_idx, *current_barcode);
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
