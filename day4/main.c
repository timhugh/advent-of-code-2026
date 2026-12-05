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
      char **new_barcodes =
          realloc(barcodes, new_capacity * sizeof(**new_barcodes));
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

    barcodes[barcode_count++] = strdup(buf);
  }

  printf("read %zu barcodes\n", barcode_count);
  for (size_t i = 0; i < barcode_count; i++) {
    printf("%s\n", barcodes[i]);
  }
}
