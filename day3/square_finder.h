#pragma once

#include <stddef.h>

typedef struct {
  size_t width, height;
  char *cells;
  size_t cells_capacity;
} map_t;

unsigned int count_all_squares(const map_t *map, char tree_character);
