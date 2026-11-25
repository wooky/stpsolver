#include "solver.h"
#include "board.h"
#include "circbuf.h"
#include "logger.h"
#include "tileutil.h"

MAKE_CIRCBUF(Tile*, tile)

uint8_t _add_tile_border(BoardParams* params, uint16_t idx)
{
  if (params->is_wraparound)
  {
    return 0;
  }
  uint8_t flags = 0;
  if (idx < params->width)
  {
    flags |= DIRECTION_NORTH;
  }
  else if (idx >= params->width * (params->height - 1))
  {
    flags |= DIRECTION_SOUTH;
  }
  if (idx % params->width == 0)
  {
    flags |= DIRECTION_WEST;
  }
  else if (idx % params->width == params->width - 1) {
    flags |= DIRECTION_EAST;
  }
  return flags;
}

bool solver_solve_board(Board *board)
{
  // Allocate enough space to fit every tile and their neighbors
  __attribute__((cleanup(tile_circbuf_cleanup))) Circbuf_tile *circbuf = tile_circbuf_new(board->params.width * board->params.height * 5);
  if (!circbuf)
  {
    LOG_ERROR("Circular buffer allocation failure");
    return false;
  }

  // The source tile is the one in the center of the board
  // If width/height is even, it's the tile to the right/bottom of the actual center
  uint16_t source_tile_idx = (board->params.height / 2) * board->params.width + (board->params.width / 2);

  // Add missing tile info and push it to the buffer for processing
  for (uint16_t idx = 0; idx < board->params.width * board->params.height; idx++)
  {
    Tile *tile = &board->tiles[idx];
    tile->idx = idx;
    tile->wall_directions |= _add_tile_border(&board->params, idx);
    tile->mandatory_directions = 0;
    tile->is_frozen = false;
    tile->is_source = idx == source_tile_idx;
    tile->is_leaf = !tile->is_source && tile_is_leaf(tile);
    (void) tile_circbuf_push(circbuf, tile); // TODO
  }

  // Process all tiles
  for (Tile *tile = tile_circbuf_pop(circbuf); tile; tile = tile_circbuf_pop(circbuf))
  {
    // Skip frozen tiles, they don't need to be processed
    if (tile->is_frozen)
    {
      continue;
    }
  }

  return true;
}
