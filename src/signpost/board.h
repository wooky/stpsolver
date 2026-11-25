#pragma once

#include "tile.h"

typedef struct {
  uint8_t width;
  uint8_t height;
} BoardParams;

typedef struct {
  BoardParams params;
  Tile tiles[];
} Board;

[[nodiscard]] bool board_init(Board** board, BoardParams params);
void board_cleanup(Board** board_ptr);
