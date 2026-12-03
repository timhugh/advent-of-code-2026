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
  for (size_t size = 1; size < largest_square; size++) {
    size_t x = start_x + size;
    size_t y = start_y + size;

    for (size_t rotation = 0; rotation < size; rotation++) {
      bool points[4] = {
          // top left
          map->cells[start_y * map->width + start_x + rotation] ==
              tree_character,
          // bottom left
          map->cells[(y - rotation) * map->width + start_x] == tree_character,
          // top right
          map->cells[(start_y + rotation) * map->width + x] == tree_character,
          // bottom right
          map->cells[y * map->width + x - rotation] == tree_character,
      };

      bool all_trees = true;
      for (size_t i = 0; i < 4; i++) {
        if (!points[i]) {
          all_trees = false;
          break;
        }
      }

      if (all_trees)
        count++;
    }
  }
  return count;
}

unsigned int count_all_squares(const map_t *map, char tree_character) {
  unsigned int count = 0;
  for (size_t x = 0; x < map->width - 1; x++) {
    for (size_t y = 0; y < map->height - 1; y++) {
      const size_t i = y * map->width + x;
      count += count_squares_for_position(map, x, y, tree_character);
    }
  }
  return count;
}
