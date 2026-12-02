#include <ctype.h>
#include <limits.h>
#include <stdio.h>

constexpr int waypoints[UCHAR_MAX + 1] = {
    ['r'] = 0, ['o'] = 1, ['y'] = 2, ['g'] = 3, ['b'] = 4, ['v'] = 5,
};
constexpr int wp_max = 6;

// To get the distance from one waypoint to another, we can just take the
// difference and modulo.
static inline int get_distance(char from, char to) {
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

int main(int argc, char **argv) {
  /*
   * Step 1: Open our input program file
   */
  if (argc != 2) {
    fprintf(stderr, "first argument must be a path to robot program file\n");
    return 1;
  }

  const char *program_path = argv[1];
  FILE *file = fopen(program_path, "r");
  if (!file) {
    perror("fopen");
    return 1;
  }

  /*
   * Step 2: Iterate over each character in the file and accumulate distance as
   * we go
   */
  char buf[2];
  int total_distance = 0;
  char current = 'r';
  while (fgets(buf, sizeof(buf), file)) {
    char next = buf[0];

    if (isspace(next))
      continue;

    int distance = get_distance(current, next);
    total_distance += distance;
    current = next;
  }

  printf("Completed route %s. Distance travelled: %d\n", program_path,
         total_distance);
}
