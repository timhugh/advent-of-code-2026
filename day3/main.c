#include "square_finder.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "first argument must be a path to an ids file\n");
    return 1;
  }

  const char *map_path = argv[1];
  FILE *file = fopen(map_path, "r");
  if (!file) {
    perror("fopen");
    return 1;
  }

  map_t map = {0};

  size_t offset = 0;
  char buf[1024];
  while (fgets(buf, sizeof(buf), file)) {
    size_t len = strlen(buf) - 1;

    // we're assuming the map is square (subtracting 1 for the newline)
    // TODO: we're also unnecessarily assigning this every iteration
    map.width = map.height = len;

    // check if map.cells needs to be resized
    if (map.cells_capacity < offset + len) {
      size_t new_capacity = map.cells_capacity == 0 ? 4 : map.cells_capacity;
      while (new_capacity < offset + len) {
        new_capacity *= 2;
      }
      char *new_cells = realloc(map.cells, new_capacity);
      if (!new_cells) {
        perror("realloc");
        fclose(file);
        if (map.cells)
          free(map.cells);
        return 1;
      }
      map.cells = new_cells;
      map.cells_capacity = new_capacity;
    }

    memcpy(map.cells + offset, buf, len);
    offset += len;
  }
  fclose(file);

  if (map.width * map.height != offset) {
    fprintf(
        stderr,
        "invalid map! %zu map cells were read, but the map is %zu x %zu (aka "
        "%zu cells)\n",
        offset, map.width, map.height, map.width * map.height);
  }

  unsigned int square_count = count_all_squares(&map, '#');
  printf("map %s contains %d squares\n", map_path, square_count);
  free(map.cells);
}
