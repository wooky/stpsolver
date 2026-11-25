#include "solver.h"
#include "board.h"
#include "circbuf.h"
#include "logger.h"
#include "tile.h"
#include "tileutil.h"
#include <string.h>

MAKE_CIRCBUF(Tile*, tile)

bool _push_first_tile(
  Board* board,
  Circbuf_tile* circbuf,
  const uint8_t idx,
  const uint8_t pointing_to_count,
  const uint8_t pointed_by_count
) {
  Tile *tile = &board->tiles[idx];
  BoardParams params = board->params;
  if (tile->pointing_to_idxs)
  {
    uint8_t array_idx = 0;
    for (
      uint8_t pointing_to_idx = tile_next_idx(params, idx, tile->direction);
      pointing_to_idx != NO_NUMBER;
      pointing_to_idx = tile_next_idx(params, pointing_to_idx, tile->direction), array_idx++
    ) {
      LOG_DEBUG("Tile %d is pointing to %d", idx, pointing_to_idx);
      tile->pointing_to_idxs[array_idx] = pointing_to_idx;
    }
    memset(&tile->pointing_to_idxs[array_idx], NO_NUMBER, pointing_to_count - array_idx);
  }
  if (tile->pointed_by_idxs)
  {
    uint8_t array_idx = 0;
    for (Direction d = (Direction)(DIRECTION_FIRST + 1); d != DIRECTION_LAST; d++)
    {
      for (
        uint8_t pointed_by_idx = tile_prev_idx(params, idx, d);
        pointed_by_idx != NO_NUMBER;
        pointed_by_idx = tile_prev_idx(params, pointed_by_idx, d)
      ) {
        if (board->tiles[pointed_by_idx].direction == d)
        {
          LOG_DEBUG("Tile %d is pointed by %d", idx, pointed_by_idx);
          tile->pointed_by_idxs[array_idx] = pointed_by_idx;
          array_idx++;
        }
      }
    }
    memset(&tile->pointed_by_idxs[array_idx], NO_NUMBER, pointed_by_count - array_idx);
  }
  return tile_circbuf_push(circbuf, tile);
}

bool solver_solve_board(Board* board)
{
  uint8_t tile_count = board->params.width * board->params.height;
  uint8_t max_pointing_to_count = (board->params.width > board->params.height ? board->params.width : board->params.height) - 1;
  uint8_t max_pointed_by_count = tile_count; // TODO optimize this
  __attribute__((cleanup(tile_circbuf_cleanup))) Circbuf_tile *circbuf = tile_circbuf_new(tile_count * (max_pointing_to_count + max_pointed_by_count));
  if (!circbuf)
  {
    return false;
  }

  for (uint8_t i = 0; i < tile_count; i++)
  {
    Tile *tile_ptr = &board->tiles[i];
    uint8_t pointing_to_count = tile_ptr->number == tile_count ? 0 : max_pointing_to_count;
    uint8_t pointed_by_count = tile_ptr->number == 1 ? 0 : max_pointed_by_count;
    if (!tile_init_ptrs(&board->tiles[i], pointing_to_count, pointed_by_count))
    {
      return false;
    }
    if (!_push_first_tile(board, circbuf, i, pointing_to_count, pointed_by_count))
    {
      return false;
    }
  }

  // TODO
  return true;
}
