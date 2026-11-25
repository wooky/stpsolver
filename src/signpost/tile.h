#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef enum {
  DIRECTION_FIRST = -1,
  DIRECTION_N = 0,
  DIRECTION_NE,
  DIRECTION_E,
  DIRECTION_SE,
  DIRECTION_S,
  DIRECTION_SW,
  DIRECTION_W,
  DIRECTION_NW,
  DIRECTION_LAST,
} Direction;

#define NO_NUMBER UINT8_MAX

typedef struct {
  uint8_t* pointing_to_idxs;
  uint8_t* pointed_by_idxs;
  uint8_t number;
  Direction direction: 8; // force it to 8-bits
} Tile;

void tile_init(Tile* tile);
[[nodiscard]] bool tile_init_ptrs(Tile* tile, uint8_t pointing_to_count, uint8_t pointed_by_count);
void tile_free(Tile* tile);
