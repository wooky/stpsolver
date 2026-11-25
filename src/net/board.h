#pragma once

#include "tile.h"
#include <stdlib.h>

typedef struct {
  uint8_t width;
  uint8_t height;
  bool is_wraparound;
} BoardParams;

typedef struct {
  BoardParams params;
  Tile tiles[];
} Board;

static inline void board_free(Board* board) { free(board); }
