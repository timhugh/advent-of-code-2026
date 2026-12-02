#pragma once

#include <assert.h>
#include <stdint.h>
#include <stdio.h>

typedef enum : int {
  wp_red,
  wp_orange,
  wp_yellow,
  wp_green,
  wp_blue,
  wp_violet,
} waypoint_t;

constexpr int wp_max = wp_violet;

static inline waypoint_t waypoint_from_char(char c) {
  switch (c) {
  case 'r':
    return wp_red;
  case 'o':
    return wp_orange;
  case 'y':
    return wp_yellow;
  case 'g':
    return wp_green;
  case 'b':
    return wp_blue;
  case 'v':
    return wp_violet;
  }
  fprintf(stderr, "no mapping for waypoint '%c'\n", c);
  assert(false && "unknown waypoint character");
}

static inline int get_distance(char from, char to) {
  if (from == to) {
    return wp_max;
  }

  waypoint_t wp_from = waypoint_from_char(from);
  waypoint_t wp_to = waypoint_from_char(to);

  int diff = (wp_to % wp_from + wp_from) % wp_from;
  return diff % wp_max;
}
