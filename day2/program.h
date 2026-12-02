#pragma once

#include <limits.h>

static const int waypoints[UCHAR_MAX + 1] = {
    ['r'] = 0, ['o'] = 1, ['y'] = 2, ['g'] = 3, ['b'] = 4, ['v'] = 5,
};
static const int wp_max = 6;

int get_distance(char from, char to);

int run_program(const char *program);

char *optimize_program(const char *program);

char *read_file(const char *path);
