#include "square_finder.h"
#include <stddef.h>
#include <stdio.h>

typedef struct {
  const map_t map;
  unsigned int expected_count;
} test_case_t;

static test_case_t test_cases[] = {
    {
        .map = {.width = 5,
                .height = 5,
                .cells = "#...#\n"
                         ".....\n"
                         ".....\n"
                         ".....\n"
                         "#...#\n"},
        .expected_count = 1,
    },
    {
        .map = {.width = 5,
                .height = 5,
                .cells = ".#..#\n"
                         ".....\n"
                         ".....\n"
                         ".#..#\n"
                         ".....\n"

        },
        .expected_count = 1,
    },
    {
        .map = {.width = 5,
                .height = 5,
                .cells = ".....\n"
                         ".....\n"
                         ".##..\n"
                         ".##..\n"
                         ".....\n"},
        .expected_count = 1,
    },
    {
        .map = {.width = 5,
                .height = 5,
                .cells = "#.###\n"
                         ".##.#\n"
                         "##.##\n"
                         ".#.#.\n"
                         ".##.#\n"},
        .expected_count = 1,
    },
    {
        .map = {.width = 4,
                .height = 4,
                .cells = "#..#\n"
                         ".##.\n"
                         ".##.\n"
                         "#..#\n"},
        .expected_count = 2,
    },
    {
        .map = {.width = 5,
                .height = 5,
                .cells = "#...#\n"
                         ".....\n"
                         "..#.#\n"
                         ".....\n"
                         "#.#.#\n"},
        .expected_count = 2,
    },
    {
        .map = {.width = 7,
                .height = 7,
                .cells = "#...#..\n"
                         ".......\n"
                         "..#...#\n"
                         ".......\n"
                         "#...#..\n"
                         ".......\n"
                         "..#...#\n"},
        .expected_count = 2,
    },
    {
        .map = {.width = 5,
                .height = 5,
                .cells = ".##..\n"
                         ".##.#\n"
                         ".....\n"
                         "#.##.\n"
                         "..##.\n"},
        .expected_count = 2,
    },
    {
        .map = {.width = 5,
                .height = 5,
                .cells = "#.#.#\n"
                         ".....\n"
                         "#.#.#\n"
                         ".....\n"
                         "#.#.#\n"},
        .expected_count = 5,
    },
    {
        .map = {.width = 5,
                .height = 5,
                .cells = "#####\n"
                         "#####\n"
                         "#####\n"
                         "#####\n"
                         "#####\n"},
        .expected_count = 30,
    },
};

int main() {
  bool fail;
  size_t num_test_cases = sizeof(test_cases) / sizeof(test_case_t);
  for (size_t i = 0; i < num_test_cases; i++) {
    test_case_t *test = &test_cases[i];
    unsigned int count = count_all_squares(&test->map, '#');
    if (count != test->expected_count) {
      fail = true;
      fprintf(stderr, "case %zu: expected %d got %d\n", i, test->expected_count,
              count);
    }
  }

  return fail ? 1 : 0;
}
