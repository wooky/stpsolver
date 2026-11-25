#pragma once

#include "board.h"

[[nodiscard]] uint8_t tile_next_idx(BoardParams params, uint8_t idx, Direction direction);
[[nodiscard]] uint8_t tile_prev_idx(BoardParams params, uint8_t idx, Direction direction);
