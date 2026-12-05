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

  char **barcodes = NULL;
  size_t barcode_count = 0;
  size_t barcode_capacity = 0;

  char buf[256];
  while (fgets(buf, sizeof(buf), file)) {
    // resize array if necessary
    if (barcode_count == barcode_capacity) {
      size_t new_capacity = barcode_capacity == 0 ? 4 : barcode_capacity;
      while (new_capacity <= barcode_capacity) {
        new_capacity *= 2;
      }
      char **new_barcodes = realloc(barcodes, new_capacity * sizeof(char *));
      if (!new_barcodes) {
        fprintf(stderr, "failed to allocate memory for barcodes\n");
        if (barcodes)
          free(barcodes);
        fclose(file);
        return 1;
      }
      barcodes = new_barcodes;
      barcode_capacity = new_capacity;
    }
    char *copy = malloc((max_barcode_length + 1) * sizeof(*copy));
    size_t len = strcspn(buf, "\n");
    memcpy(copy, buf, len);
    copy[len] = '\0';
    barcodes[barcode_count++] = copy;
  }

  unsigned int total_num_instructions = 0;
  for (size_t i = 0; i < barcode_count; i++) {
    char instructions[max_barcode_length];
    char resolved[max_barcode_length];
    unsigned int num_instructions =
        find_optimal_instructions(barcodes[i], instructions, resolved);
    total_num_instructions += num_instructions;
    printf("solved '%s': instructions '%s' (%d) produced '%s'\n", barcodes[i],
           instructions, num_instructions, resolved);
  }
  printf("Total number of instructions: %d\n", total_num_instructions);
}
