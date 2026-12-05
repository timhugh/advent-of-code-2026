#include "barcode_resolver.h"
#include <_string.h>
#include <stdio.h>
#include <stdlib.h>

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

  char *barcode;
  size_t barcode_length = 0;
  size_t barcode_capacity = 0;

  char buf[256];
  while (fgets(buf, sizeof(buf), file)) {
    size_t buf_len = strcspn(buf, "\n");

    // resize array if necessary
    if (barcode_capacity < barcode_length + buf_len + 1) {
      size_t new_capacity = barcode_capacity == 0 ? 4 : barcode_capacity;
      while (new_capacity <= barcode_capacity) {
        new_capacity *= 2;
      }
      char *new_barcode = realloc(barcode, new_capacity * sizeof(char));
      if (!new_barcode) {
        fprintf(stderr, "failed to allocate memory for barcodes\n");
        if (barcode)
          free(barcode);
        fclose(file);
        return 1;
      }
      barcode = new_barcode;
      barcode_capacity = new_capacity;
    }
    memcpy(barcode + (barcode_length - 1), buf, buf_len);
    barcode_length += buf_len;
  }

  printf("read barcode of length %zu\n", barcode_length);

  char instruction[barcode_length];
  unsigned int num_instructions =
      find_optimal_instructions(barcode, barcode_length, instruction);

  printf("Found solution '%s' (length %d)\n", instruction, num_instructions);
}
