#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef struct {
  uint16_t idx;
  uint8_t shape_directions: 4;
  uint8_t wall_directions: 4;
  uint8_t mandatory_directions: 4;
  bool is_frozen: 1;
  bool is_source: 1;
  bool is_leaf: 1;
} Tile;
