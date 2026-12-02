#include "day2.h"
#include <ctype.h>
#include <stdio.h>

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "first argument must be a path to robot program file\n");
    return 1;
  }

  FILE *file = fopen(argv[1], "r");
  if (!file) {
    perror("fopen");
    return 1;
  }

  char buf[2];
  int total_distance = 0;
  char current = 'r';
  while (fgets(buf, sizeof(buf), file)) {
    char next = buf[0];

    if (isspace(next))
      continue;

    int distance = get_distance(current, next);
    total_distance += distance;
    printf("distance from %c to %c: %d (total %d)\n", current, next, distance,
           total_distance);
    current = next;
  }

  printf("Route complete. Distance travelled: %d\n", total_distance);
}
