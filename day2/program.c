#include "program.h"
#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// To get the distance from one waypoint to another, we can just take the
// difference and modulo.
int get_distance(char from, char to) {
  // if we're traveling to the same color, we want to loop the entire array
  // instead of just returning 0
  if (from == to) {
    return wp_max;
  }

  // some systems use signed chars by default, so we explicitly convert to
  // prevent negative indices
  int wp_from = waypoints[(unsigned char)from];
  int wp_to = waypoints[(unsigned char)to];

  // modulo operator in C is actually a remainder operator. by adding from and
  // taking the remainder a second time, we'll always get a positive number
  // between 0 and wp_max
  return ((wp_to - wp_from) % wp_max + wp_max) % wp_max;
}

int run_program(const char *program) {
  size_t program_len = strlen(program);
  int total_distance = 0;
  char current = 'r';
  for (size_t i = 0; i < program_len; i++) {
    char next = program[i];

    if (isspace(next))
      continue;

    int distance = get_distance(current, next);
    total_distance += distance;
    current = next;
  }
  return total_distance;
}

char *optimize_program(const char *program) {}

char *read_file(const char *path) {
  FILE *file = fopen(path, "rb");
  if (!file) {
    perror("fopen");
    return NULL;
  }

  if (fseek(file, 0, SEEK_END) != 0) {
    perror("fseek");
    fclose(file);
    return NULL;
  }

  long file_len = ftell(file);
  if (file_len < 0) {
    perror("ftell");
    fclose(file);
    return NULL;
  }
  rewind(file);

  char *buffer = malloc(file_len * sizeof(*buffer));
  if (!buffer) {
    perror("malloc");
    fclose(file);
    return NULL;
  }

  size_t bytes_read = fread(buffer, 1, file_len, file);
  if (bytes_read != file_len) {
    perror("fread");
    fclose(file);
    return NULL;
  }

  buffer[bytes_read] = '\0';
  return buffer;
}
