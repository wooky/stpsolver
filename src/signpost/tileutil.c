#include "tileutil.h"
#include "tile.h"

int8_t direction_horizontal_deltas[] = { 0, 1, 1, 1, 0, -1, -1, -1 };
int8_t direction_vertical_deltas[] = { -1, -1, 0, 1, 1, 1, 0, -1 };
Direction direction_opposites[] = { DIRECTION_S, DIRECTION_SW, DIRECTION_W, DIRECTION_NW, DIRECTION_N, DIRECTION_NE, DIRECTION_E, DIRECTION_SE };

uint8_t tile_next_idx(BoardParams params, uint8_t idx, Direction direction)
{
  uint8_t row = (idx / params.width) + direction_vertical_deltas[direction];
  if (row >= params.height || row == NO_NUMBER)
  {
    return NO_NUMBER;
  }
  uint8_t col = (idx % params.width) + direction_horizontal_deltas[direction];
  if (col >= params.width || col == NO_NUMBER)
  {
    return NO_NUMBER;
  }
  return (row * params.width) + col;
}

uint8_t tile_prev_idx(BoardParams params, uint8_t idx, Direction direction)
{
  return tile_next_idx(params, idx, direction_opposites[direction]);
}
