#pragma once

#include "tile.h"

// Directions derived from Game ID
typedef enum {
  DIRECTION_EAST = 1,
  DIRECTION_NORTH = 2,
  DIRECTION_WEST = 4,
  DIRECTION_SOUTH = 8,
} Direction;

bool tile_is_leaf(Tile* tile);
