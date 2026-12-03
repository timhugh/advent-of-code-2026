#include "square_finder.h"
#include <stddef.h>
#include <stdio.h>

static unsigned int count_squares_for_position(const map_t *map, size_t start_x,
                                               size_t start_y,
                                               char tree_character) {
  unsigned int count = 0;
  size_t remaining_x = map->width - start_x;
  size_t remaining_y = map->width - start_y;
  size_t largest_square = remaining_x > remaining_y ? remaining_y : remaining_x;
  for (size_t i = 1; i < largest_square; i++) {
    size_t x = start_x + i;
    size_t y = start_y + i;

    bool bottom_left =
        map->cells[y * (map->width + 1) + start_x] == tree_character;
    bool top_right =
        map->cells[start_y * (map->width + 1) + x] == tree_character;
    bool bottom_right = map->cells[y * (map->width + 1) + x] == tree_character;

    if (bottom_left && top_right && bottom_right)
      count++;
  }
  return count;
}

unsigned int count_all_squares(const map_t *map, char tree_character) {
  unsigned int count = 0;
  for (size_t x = 0; x < map->width - 1; x++) {
    for (size_t y = 0; y < map->height - 1; y++) {
      const size_t i = y * (map->width + 1) + x;
      if (map->cells[i] == tree_character) {
        count += count_squares_for_position(map, x, y, tree_character);
      }
    }
  }
  return count;
}
